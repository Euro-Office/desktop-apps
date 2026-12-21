#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-only
# SPDX-FileCopyrightText: Euro-Office contributors

# Builds the rpm from a stub bundle and checks that it declares the system
# libraries the app links (nss, libSM, GStreamer) and that files the build
# leaves owner-only (provenance.json, theme thumbnails) install world-readable.
set -eu
cd "$(dirname "$0")/../.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cp -R package "$tmp/package"

# Stub records and pins NOTICE and 3DPARTYLICENSE are made from
src=$tmp/src
for repo in core sdkjs web-apps sdkjs-forms desktop-sdk desktop-apps; do
  mkdir -p "$src/$repo"
  printf 'This program is based on the original ONLYOFFICE software developed by Ascensio System SIA.\nSee LICENSE for the licence terms.\n\nModifications to %s\nentry\n' "$repo" > "$src/$repo/MODIFICATIONS.txt"
done
printf 'This program is based on the original ONLYOFFICE software developed by Ascensio System SIA.\nSee LICENSE for the licence terms.\n\nModifications to DesktopEditors\nentry\n' > "$src/MODIFICATIONS.txt"
mkdir -p "$src/core/LICENSES" "$src/core/Common/3dParty/cef" "$src/core/Common/3dParty/qt"
echo 'cef_version = "1.2.3+gabc+chromium-4.5.6"' > "$src/core/Common/3dParty/cef/nc-build.py"
printf 'qt_version = "6.7.8"\nffmpeg_version = "9.8.7"\n' > "$src/core/Common/3dParty/qt/nc-build.py"
echo '- boost' > "$src/core/3DPARTY.md"
echo 'licence' > "$src/core/LICENSES/BSL-1.0.txt"

# Stub bundle with owner-only files, as the build leaves some
app=$tmp/bundle/desktopeditors
mkdir -p "$app/converter" "$app/editors/sdkjs/common/Images/theme22"
printf '#!/bin/sh\n' > "$app/DesktopEditors"
echo '<html></html>' > "$app/LICENSES.chromium.html"
echo '{}' > "$app/provenance.json"
echo 'png' > "$app/editors/sdkjs/common/Images/theme22/Image__1.png"
chmod 600 "$app/provenance.json" "$app/editors/sdkjs/common/Images/theme22/Image__1.png"
chmod 700 "$app/editors/sdkjs/common/Images/theme22"

make -C "$tmp/package" rpm SOURCE_DIR="$tmp/bundle" SOURCE_ROOT="$src" >"$tmp/build.log" 2>&1 \
  || { cat "$tmp/build.log"; echo "::error::building the stub rpm failed"; exit 1; }
rpm=$(find "$tmp/package/rpm/build/RPMS" -name '*.rpm')

for dep in nss libSM; do
  rpm -qpR "$rpm" | grep -qx "$dep" || { echo "::error::the rpm does not require $dep"; exit 1; }
done
rpm -qp --recommends "$rpm" | grep -qx gstreamer1-plugins-bad-free-libs \
  || { echo "::error::the rpm does not recommend gstreamer1-plugins-bad-free-libs"; exit 1; }

modes=$(rpm -qp --qf '[%{FILEMODES:perms} %{FILENAMES}\n]' "$rpm")
grep -qx -- '-rw-r--r-- /opt/.*/provenance.json' <<<"$modes" \
  || { echo "::error::provenance.json is not 0644 in the rpm"; exit 1; }
unreadable=$(awk '$2 ~ "^/opt/" && substr($1, 8, 1) != "r"' <<<"$modes")
[ -z "$unreadable" ] || { echo "$unreadable"; echo "::error::the rpm has files under /opt others can't read"; exit 1; }
echo "rpm requires, recommends and file modes are fine"
