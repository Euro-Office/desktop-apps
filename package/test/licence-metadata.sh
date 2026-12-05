#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-only
# SPDX-FileCopyrightText: Euro-Office contributors

# Renders debian/copyright and fails if the dropped logo term or the old
# Section 7(a) warranty clause (not in the 9.4 terms) comes back, the 9.4
# additional terms (7(b) notices, 7(e) trademarks) go missing or the SPDX
# License fields of the deb and rpm metadata regress, and
# checks that the Windows copyright strings name Euro-Office contributors
# and the Windows version info names Euro-Office, not ONLYOFFICE,
# that the macOS copyright strings keep Ascensio's copyright and the NOTICE
# attribution wording and
# that the deb and rpm ship a NOTICE with the ONLYOFFICE origin notice, and
# checks the combined MODIFICATIONS.txt and where the packages and installers
# ship it.
set -eu
cd "$(dirname "$0")/../.."
make -B -C package deb/build/debian/copyright
copyright=package/deb/build/debian/copyright
if grep -nF 'Product logo' "$copyright" package/common/license/*/*; then
  echo "::error::the dropped logo term is back in the shipped licence metadata"
  exit 1
fi
for f in "$copyright" package/common/license/opensource/LICENSE.txt; do
  for term in 'Pursuant to Sections 4, 5, and 7(b) of the License, you must retain all' 'In accordance with Section 7(e) this License does not grant any rights to'; do
    tr -s ' \n' '  ' < "$f" | grep -qF "$term" || { echo "::error::$f lacks the 9.4 term '$term'"; exit 1; }
  done
done
for field in 'License: AGPL-3.0-only' 'License: CC-BY-SA-4.0' 'License: other'; do
  grep -qx "$field" "$copyright" || { echo "::error::debian/copyright lacks '$field'"; exit 1; }
done
if tr -s ' \n' '  ' < "$copyright" | grep -qF -e 'Section 7(a)' -e 'warranty of non-infringement'; then
  echo "::error::the old Section 7(a) warranty clause is back in debian/copyright"
  exit 1
fi
# Our logos get their own stanza after the CC BY-SA images one (the last
# matching stanza wins), so Ascensio's CC BY-SA stanza no longer covers them.
brand_stanza=$(awk -v f='*/icons/hicolor/*/apps/euro-office-desktopeditors.png' 'index($0, "Files: " f) == 1 { p = 1 } p && /^$/ { exit } p' "$copyright")
cc_line=$(grep -n '^Files: \*.gif ' "$copyright" | cut -d: -f1)
brand_line=$(grep -nF "Files: "'*/icons/hicolor/*/apps/euro-office-desktopeditors.png' "$copyright" | cut -d: -f1)
[ -n "$brand_stanza" ] && [ "$brand_line" -gt "$cc_line" ] || { echo "::error::debian/copyright lacks the brand stanza after the CC BY-SA one"; exit 1; }
for want in 'Copyright: Euro-Office contributors' '           Google LLC' 'License: AGPL-3.0-only and Apache-2.0'; do
  grep -qxF -e "$want" <<<"$brand_stanza" || { echo "::error::the brand stanza lacks '$want'"; exit 1; }
done
grep -qx 'License: Apache-2.0' "$copyright" || { echo "::error::debian/copyright lacks the stand-alone Apache-2.0 licence paragraph"; exit 1; }
grep -q 'Version 3, 19 November 2007' "$copyright" || { echo "::error::AGPL text not inlined"; exit 1; }
grep -q 'Attribution-ShareAlike 4.0 International' "$copyright" || { echo "::error::CC BY-SA text not inlined"; exit 1; }
grep -qx 'License: AGPL-3.0-only AND CC-BY-SA-4.0' package/rpm/common.spec || { echo "::error::rpm License field regressed"; exit 1; }
for f in package/inno/defines.iss win-linux/src/version.h win-linux/extras/update-daemon/src/version.h win-linux/extras/projicons/src/version.h; do
  grep -q 'Ascensio System SIA, Euro-Office contributors' "$f" || { echo "::error::$f copyright string lacks Euro-Office contributors"; exit 1; }
done
for f in win-linux/src/version.h win-linux/extras/update-daemon/src/version.h win-linux/extras/projicons/src/version.h; do
  grep -q '^#define VER_COMPANYNAME_STR *"Euro-Office\\0"' "$f" || { echo "::error::$f company name is not Euro-Office"; exit 1; }
  grep -q '^#define VER_COMPANYDOMAIN_STR *"https://github.com/Euro-Office\\0"' "$f" || { echo "::error::$f company domain is not https://github.com/Euro-Office"; exit 1; }
  ! grep -i '^#define VER_[A-Z_]*_STR .*onlyoffice' "$f" || { echo "::error::$f version info names ONLYOFFICE"; exit 1; }
done
for f in macos/Euro-Office/Resources/Euro-Office-arm/Info.plist $(grep -l NSHumanReadableCopyright macos/Euro-Office/Resources/Euro-Office-arm/*.lproj/InfoPlist.strings); do
  grep -qF 'Copyright © Ascensio System SIA, Euro-Office contributors. Based on the original ONLYOFFICE software developed by Ascensio System SIA.' "$f" || { echo "::error::$f lacks the copyright and ONLYOFFICE attribution wording"; exit 1; }
done
parts=$(mktemp -d)
out=$(mktemp -d)
trap 'rm -rf "$parts" "$out"' EXIT
repos='core sdkjs web-apps sdkjs-forms desktop-sdk desktop-apps'
record() { printf 'This program is based on the original ONLYOFFICE software developed by Ascensio System SIA.\nSee LICENSE for the licence terms.\n\nModifications to %s\nentry\n' "$1"; }
for repo in $repos; do mkdir "$parts/$repo"; record "$repo" > "$parts/$repo/MODIFICATIONS.txt"; done
record DesktopEditors > "$parts/MODIFICATIONS.txt"
mkdir -p "$parts/core/LICENSES" "$parts/core/Common/3dParty/cef" "$parts/core/Common/3dParty/qt"
echo 'cef_version = "1.2.3+gabc+chromium-4.5.6"' > "$parts/core/Common/3dParty/cef/nc-build.py"
printf 'qt_version = "6.7.8"\nffmpeg_version = "9.8.7"\n' > "$parts/core/Common/3dParty/qt/nc-build.py"
echo '- boost (core list)' > "$parts/core/3DPARTY.md"
echo 'core licence text' > "$parts/core/LICENSES/BSL-1.0.txt"
# Brands of the DesktopEditors build matrix (COMPANY_NAME = PRODUCT_NAME there).
for brand in 'Euro-Office' 'Nextcloud Office'; do
  vars=("COMPANY_NAME=$brand" "PRODUCT_NAME=$brand")
  notice=$(make -C package -n -W NOTICE.m4 build SOURCE_ROOT="$parts" "${vars[@]}" | sed -n 's/.* > \(build\/.*\/NOTICE\)$/\1/p')
  [ -n "$notice" ] || { echo "::error::NOTICE is not part of the $brand package layout"; exit 1; }
  make -B -C package "$notice" SOURCE_ROOT="$parts" "${vars[@]}"
  tr -s ' \n' '  ' < "package/$notice" | grep -qF "$brand is based on the original ONLYOFFICE software developed by Ascensio System SIA. $brand is not affiliated with" \
    || { echo "::error::$brand NOTICE lacks the ONLYOFFICE origin notice"; exit 1; }
done
for t in 'Copyright (C) 2025-' '(AGPL-3.0-only) with the additional terms under its Section 7' 'https://creativecommons.org/licenses/by-sa/4.0/legalcode'; do
  cat "package/$notice" | tr -s ' \n' '  ' | grep -qF -e "$t" || { echo "::error::NOTICE lacks '$t'"; exit 1; }
done
# NOTICE and debian/copyright point to MODIFICATIONS.txt, which combines the
# records of the shipped repos; Linux packages get it next to NOTICE, the
# Windows and macOS payload through the notices target.
# Only release builds carry the dated record; other builds ship the note.
tr -s ' \n' '  ' < "package/$notice" | grep -qF 'listed in MODIFICATIONS.txt: release builds carry the full dated record, other builds point to the git history.' \
  || { echo "::error::NOTICE does not point to MODIFICATIONS.txt for release and other builds"; exit 1; }
tr -s ' \n' '  ' < "$copyright" | grep -qF 'listed in MODIFICATIONS.txt, installed next to NOTICE: release builds carry the full dated record, other builds point to the git history.' \
  || { echo "::error::debian/copyright does not point to MODIFICATIONS.txt for release and other builds"; exit 1; }
if grep -n 'with their dates' "package/$notice" "$copyright"; then
  echo "::error::NOTICE or debian/copyright says every build lists the changes with their dates"
  exit 1
fi
make -C package -n -W NOTICE.m4 build SOURCE_ROOT="$parts" | grep -q 'combine-modifications\.sh .* > build/main/usr/share/licenses/[^/]*/MODIFICATIONS\.txt\.tmp' \
  || { echo "::error::MODIFICATIONS.txt is not part of the Linux package layout"; exit 1; }
make -C package notices SOURCE_ROOT="$parts" NOTICES_DIR="$out"
grep -qF 'MODIFICATIONS.txt' "$out/NOTICE" || { echo "::error::the notices target does not render NOTICE"; exit 1; }
# Every Windows and macOS artifact ships these from the payload.
notices='LICENSE LICENSE-CC.txt 3DPARTYLICENSE NOTICE MODIFICATIONS.txt'
for f in $notices; do
  [ -s "$out/$f" ] || { echo "::error::the notices target does not emit $f"; exit 1; }
done
# 3DPARTYLICENSE: the desktop list (CEF, Qt), then core's list and licence texts.
for t in 'Chromium Embedded Framework' 'Qt 6' '- boost (core list)' 'core licence text'; do
  grep -qxF -e "$t" "$out/3DPARTYLICENSE" || { echo "::error::the payload 3DPARTYLICENSE lacks '$t'"; exit 1; }
done
# Qt is LGPL-3.0: its full text and the GPL-3.0 text (LGPLv3 section 4), no Qt 5 entry.
for t in 'permanent authorization for you to choose that version for the Library.' 'GNU GENERAL PUBLIC LICENSE Version 3, 29 June 2007' 'END OF TERMS AND CONDITIONS'; do
  tr -s ' \n' '  ' < "$out/3DPARTYLICENSE" | grep -qF -e "$t" || { echo "::error::the payload 3DPARTYLICENSE lacks the Qt licence text '$t'"; exit 1; }
done
# FFmpeg (Qt Multimedia's backend, shipped as shared libraries) is LGPL-2.1-or-later:
# its LICENSE.md and the LGPL-2.1 text; Qt Multimedia's bundled code with its notices.
for t in 'FFmpeg' 'FFmpeg: code under other licences' 'This software is based in part on the work of the Independent JPEG Group.' 'Copyright (C) 1995-2022 Jean-loup Gailly and Mark Adler.' 'Boost Software License - Version 1.0 - August 17th, 2003' 'Qt Multimedia third-party code' 'Copyright (c) 2022 Geraint Luff / Signalsmith Audio Ltd.' 'Copyright (c) 2006-2016, Matthew Conte'; do
  grep -qxF -e "$t" "$out/3DPARTYLICENSE" || { echo "::error::the payload 3DPARTYLICENSE lacks '$t'"; exit 1; }
done
for t in 'In combination the LGPL v2.1+ applies to FFmpeg.' 'GNU LESSER GENERAL PUBLIC LICENSE Version 2.1, February 1999' 'used under the GNU Lesser General Public License version 2.1 or later (LGPL-2.1-or-later).'; do
  tr -s ' \n' '  ' < "$out/3DPARTYLICENSE" | grep -qF -e "$t" || { echo "::error::the payload 3DPARTYLICENSE lacks the FFmpeg licence text '$t'"; exit 1; }
done
if grep -n 'Qt 5' "$out/3DPARTYLICENSE"; then
  echo "::error::3DPARTYLICENSE names Qt 5, the build links Qt 6"
  exit 1
fi
make -C package -n -W NOTICE.m4 build SOURCE_ROOT="$parts" | grep -qF "$parts/core/LICENSES/*" \
  || { echo "::error::the Linux 3DPARTYLICENSE lacks core's third-party list"; exit 1; }
cmp -s "$out/LICENSE" package/common/license/opensource/LICENSE.txt || { echo "::error::the payload LICENSE is not the licence"; exit 1; }
combined="$out/MODIFICATIONS.txt"
[ "$(grep -c '^This program is based on the original ONLYOFFICE software' "$combined")" = 1 ] \
  || { echo "::error::the combined MODIFICATIONS.txt does not have the preamble exactly once"; exit 1; }
for repo in $repos DesktopEditors; do
  [ "$(grep -cx "Modifications to $repo" "$combined")" = 1 ] \
    || { echo "::error::the combined MODIFICATIONS.txt lacks one section for $repo"; exit 1; }
done
[ "$(grep -c '^Modifications to ' "$combined")" = 7 ] || { echo "::error::the combined MODIFICATIONS.txt has unexpected sections"; exit 1; }
echo 'entry' > "$parts/desktop-sdk/MODIFICATIONS.txt"
if make -B -C package notices SOURCE_ROOT="$parts" NOTICES_DIR="$out" >/dev/null 2>&1; then
  echo "::error::combining MODIFICATIONS.txt succeeds with a part that has no section"
  exit 1
fi
rm "$parts/desktop-sdk/MODIFICATIONS.txt"
if make -B -C package notices SOURCE_ROOT="$parts" NOTICES_DIR="$out" >/dev/null 2>&1; then
  echo "::error::combining MODIFICATIONS.txt succeeds with a missing part"
  exit 1
fi
# The zip and the installers ship the whole payload root.
grep -qF '& 7z a -y "$ZipFile" "..\$BuildDir\desktop\*"' package/make_zip.ps1 \
  || { echo "::error::the zip no longer ships the payload root"; exit 1; }
grep -qF 'Source: "{#BUILD_DIR}\desktop\*"; DestDir: {app};' package/inno/common.iss \
  || { echo "::error::the Inno installer no longer ships the payload root"; exit 1; }
grep -qF '"NewSync APPDIR ..\$BuildDir\desktop ' package/make_advinst.ps1 \
  || { echo "::error::the MSI no longer ships the payload root"; exit 1; }
# The payload carries the licence, so nothing installs its own copy next to it.
record desktop-sdk > "$parts/desktop-sdk/MODIFICATIONS.txt"
linux_build=$(make -C package -n -B build SOURCE_ROOT="$parts")
if grep -nE 'opensource.LICENSE[.]txt' package/inno/common.iss package/make_advinst.ps1 \
  || grep -E '/opt/.*/LICENSE[.]txt$' <<< "$linux_build"; then
  echo "::error::a package installs the opensource licence next to the payload's LICENSE"
  exit 1
fi
# Lists of the payload files: the macOS app, and in a DesktopEditors checkout
# the macOS staging and the Windows payload extraction.
lists=('macos/Euro-Office.xcodeproj/project.pbxproj:for f in [^;]*; do\\n  cp -v [^|]*\${contents_path}/Resources/')
superrepo=${SUPERREPO:-..}
if [ -f "$superrepo/build/macos/stage.sh" ]; then
  grep -qxF 'for f in ${NOTICE_FILES}; do cp "${PAYLOAD_DIR}/${f}" "${STAGE_DIR}/"; done' "$superrepo/build/macos/stage.sh" \
    || { echo "::error::stage.sh does not copy NOTICE_FILES into the app"; exit 1; }
  lists+=("$superrepo/build/macos/stage.sh:^NOTICE_FILES=.*" "$superrepo/build/windows/build.ps1:^[[:space:]]*\$paths = .*")
  for f in desktop-composer packages; do
    for src in 'core/3DPARTY.md /src/core/' 'core/LICENSES/ /src/core/LICENSES/' 'core/Common/3dParty/cef/nc-build.py /src/core/Common/3dParty/cef/' 'core/Common/3dParty/qt/nc-build.py /src/core/Common/3dParty/qt/'; do
      grep -qxF "    COPY $src" "$superrepo/build/.docker/$f.bake.Dockerfile" \
        || { echo "::error::$f.bake.Dockerfile does not copy $src for the licence files"; exit 1; }
    done
    grep -qF 'BUILD_COMMITS="${BUILD_COMMITS}"' "$superrepo/build/.docker/$f.bake.Dockerfile" \
      || { echo "::error::$f.bake.Dockerfile does not pass BUILD_COMMITS to NOTICE"; exit 1; }
  done
  # 3DPARTYLICENSE names the Qt major version of core's pin.
  qt_pin=${QT_PIN:-$superrepo/core/Common/3dParty/qt/nc-build.py}
  if [ -f "$qt_pin" ]; then
    qt=$(sed -n 's/^qt_version = "\([0-9]*\)\..*"$/\1/p' "$qt_pin")
    grep -qxF "Qt $qt" package/common/license/3dparty/3DPARTYLICENSE \
      || { echo "::error::3DPARTYLICENSE does not name Qt '$qt' of core's pin"; exit 1; }
    ffmpeg=$(sed -n 's/^ffmpeg_version = "\(.*\)"$/\1/p' "$qt_pin")
    tr -s ' \n' '  ' < package/common/license/3dparty/3DPARTYLICENSE | grep -qF "from the FFmpeg $ffmpeg source." \
      || { echo "::error::3DPARTYLICENSE does not have the FFmpeg texts of core's pin ($ffmpeg)"; exit 1; }
  else
    echo "no core checkout in $superrepo, skipping the Qt version check"
  fi
else
  echo "no DesktopEditors checkout at $superrepo, skipping its payload lists"
fi
for entry in "${lists[@]}"; do
  file=${entry%%:*} line=$(grep -o "${entry#*:}" "${entry%%:*}" || true)
  for f in $notices; do
    case " $(echo "$line" | tr "'/\",;" '     ') " in
      *" $f "*) ;;
      *) echo "::error::$file does not ship $f"; exit 1 ;;
    esac
  done
done
# Chromium's credits from the CEF distribution ship next to 3DPARTYLICENSE:
# the CMake install (Windows payload, Linux /opt), /usr/share/licenses, the
# macOS app (from the desktop-sdk staging dir), and NOTICE names the file.
credits=LICENSES.chromium.html
tr -s ' \n' '  ' < win-linux/CMakeLists.txt | grep -qF 'install(FILES "${CEF_ROOT}/CREDITS.html" DESTINATION ${CMAKE_INSTALL_BINDIR} RENAME '"$credits"' )' \
  || { echo "::error::the CMake install does not ship the CEF credits as $credits"; exit 1; }
grep -qE "^install -m 644 -D /.*/desktopeditors/$credits build/main/usr/share/licenses/[^/]+/$credits\$" <<< "$linux_build" \
  || { echo "::error::the Linux packages do not ship $credits next to 3DPARTYLICENSE"; exit 1; }
grep -o "${lists[0]#*:}" "${lists[0]%%:*}" | grep -qF " $credits;" \
  || { echo "::error::the macOS app does not ship $credits"; exit 1; }
for f in "package/$notice" "$out/NOTICE" "$copyright"; do
  grep -qF "$credits" "$f" || { echo "::error::$f does not point to $credits"; exit 1; }
done
# Written offer for the LGPL/MPL parts of libcef, for the CEF version core pins.
offer='For these components we offer the complete corresponding source code on request to euro-office-team@proton.me, for no more than the cost of providing it. This offer is valid for at least three years after we last distribute this version.'
tr -s ' \n' '  ' < "$out/NOTICE" | grep -qF "$offer" || { echo "::error::NOTICE lacks the written offer for the CEF components"; exit 1; }
tr -s ' \n' '  ' < "$out/NOTICE" | grep -qF 'Chromium Embedded Framework (CEF) 1.2.3+gabc, based on Chromium 4.5.6.' \
  || { echo "::error::NOTICE does not name the CEF and Chromium version of core's pin"; exit 1; }
tr -s ' \n' '  ' < "$out/NOTICE" | grep -qF 'The Linux and Windows builds use Qt 6.7.8 under the LGPL-3.0; 3DPARTYLICENSE has the texts of the LGPL-3.0 and the GNU GPL version 3. For Qt we offer the complete corresponding source code on request to euro-office-team@proton.me, for no more than the cost of providing it. This offer is valid for at least three years after we last distribute this version.' \
  || { echo "::error::NOTICE lacks the written offer for Qt of core's pin"; exit 1; }
tr -s ' \n' '  ' < "$out/NOTICE" | grep -qF "Qt Multimedia's media backend uses FFmpeg 9.8.7 under the LGPL-2.1-or-later, with some files under permissive licences; 3DPARTYLICENSE has their texts. For FFmpeg we offer the complete corresponding source code on request to euro-office-team@proton.me, for no more than the cost of providing it. This offer is valid for at least three years after we last distribute this version." \
  || { echo "::error::NOTICE lacks the written offer for FFmpeg of core's pin"; exit 1; }
# NOTICE names the exact source of a build given its commits, else the org.
grep -qxF 'https://github.com/Euro-Office' "$out/NOTICE" || { echo "::error::NOTICE without BUILD_COMMITS lacks the generic source line"; exit 1; }
a=$(printf '1%.0s' {1..40}) b=$(printf '2%.0s' {1..40})
make -B -C package notices SOURCE_ROOT="$parts" NOTICES_DIR="$out" PRODUCT_VERSION=9.4.0 BUILD_NUMBER=1 BUILD_COMMITS="DesktopEditors=$a core=$b "
tr -s ' \n' '  ' < "$out/NOTICE" | grep -qF "source code of this version, 9.4.0-1, is commit $a of DesktopEditors: https://github.com/Euro-Office/DesktopEditors/tree/$a with its components at these commits: core $b The written offers above refer to this version." \
  || { echo "::error::NOTICE does not name the source commits of the build"; exit 1; }
make -B -C package notices SOURCE_ROOT="$parts" NOTICES_DIR="$out"
for pin in 'qt_version = None\nffmpeg_version = "9.8.7"''qt_version = "6.7.8"\nffmpeg_version = None'; do
  printf "$pin\n" > "$parts/core/Common/3dParty/qt/nc-build.py"
  if make -B -C package notices SOURCE_ROOT="$parts" NOTICES_DIR="$out" >/dev/null 2>&1; then
    echo "::error::NOTICE renders without core's Qt or FFmpeg version"
    exit 1
  fi
done
printf 'qt_version = "6.7.8"\nffmpeg_version = "9.8.7"\n' > "$parts/core/Common/3dParty/qt/nc-build.py"
echo 'cef_version = None' > "$parts/core/Common/3dParty/cef/nc-build.py"
if make -B -C package notices SOURCE_ROOT="$parts" NOTICES_DIR="$out" >/dev/null 2>&1; then
  echo "::error::NOTICE renders without core's CEF version"
  exit 1
fi
echo 'cef_version = "1.2.3+gabc+chromium-4.5.6"' > "$parts/core/Common/3dParty/cef/nc-build.py"
if [ -f "$superrepo/desktop-sdk/ChromiumBasedEditors/lib/package_mac_helpers.sh" ]; then
  grep -qF "/CREDITS.html\" \"\${OUT_DIR}/$credits\"" "$superrepo/desktop-sdk/ChromiumBasedEditors/lib/package_mac_helpers.sh" \
    || { echo "::error::the macOS staging dir does not get $credits"; exit 1; }
fi
# LGPL-2.1 section 6 and LGPL-3.0 section 4: the start page About shows the
# Qt and FFmpeg copyright notices next to ours (not on macOS, which has neither).
grep -qF "\${utils.isMacOS ? '' : \`<div class=\"about-legal\">\${_lgplNotice}</div>\`}" common/loginpage/src/panelabout.js \
  && grep -qF "Uses Qt, &copy; The Qt Company Ltd., under the LGPL-3.0, and FFmpeg, &copy; the FFmpeg developers, " common/loginpage/src/panelabout.js \
  || { echo "::error::the start page About lacks the Qt and FFmpeg copyright notices"; exit 1; }
# Upstream files the stamp can't parse carry our notice by hand; REUSE.toml lists them.
hand=$(sed -n '/our notice added by hand/,/^]/s/^ *"\(.*\)",*$/\1/p' REUSE.toml)
[ -n "$hand" ] || { echo "::error::REUSE.toml lists no hand-noticed files"; exit 1; }
for f in $hand; do
  grep -qF 'Modified by Euro-Office contributors, see MODIFICATIONS.txt' "$f" || { echo "::error::$f lacks our notice"; exit 1; }
done
echo "licence metadata OK"
