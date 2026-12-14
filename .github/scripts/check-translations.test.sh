#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Euro-Office contributors
# SPDX-License-Identifier: AGPL-3.0-only

# Self-check of check-translations.sh: each line is the expected exit code and a changed path

cd "$(dirname "$0")" || exit 1
failed=0
mode=
check() {
  local want=$1 got
  shift
  printf "%s\n" "$@" | ./check-translations.sh ${mode:+"$mode"} >/dev/null
  got=$?
  if [[ $got != "$want" ]]; then
    echo "FAIL: expected exit $want, got $got for: $*"
    failed=1
  fi
}

while read -r want file; do
  check "$want" "$file"
done <<EOF
1 common/loginpage/locale/de.json
1 common/loginpage/locale/it-IT.json
1 common/loginpage/noconnect/l10n/pt_BR.json
1 macos/Euro-Office/de.lproj/Localizable.strings
1 macos/Euro-Office/sr-Latn-RS.lproj/Localizable.stringsdict
1 macos/Euro-Office/fr.lproj/MoveApplication.strings
0 common/loginpage/locale/en.json
0 common/loginpage/noconnect/l10n/en.json
0 macos/Euro-Office/Base.lproj/Localizable.strings
0 macos/Euro-Office/en.lproj/Localizable.strings
0 macos/Euro-Office/de.lproj/Main.strings
0 macos/Euro-Office/Resources/Euro-Office-arm/de.lproj/InfoPlist.strings
0 win-linux/langs/de.ts
0 win-linux/langs/en.ts
0 common/loginpage/src/locale.js
0 common/loginpage/locale/de.json.bak
EOF

# a violation among allowed files fails, no changes pass
check 1 common/loginpage/locale/en.json common/loginpage/locale/de.json
check 0 ''

# --only-translations passes Weblate's PRs: translations only, nothing else
mode=--only-translations
check 0 common/loginpage/locale/de.json common/loginpage/noconnect/l10n/fr.json
check 0 macos/Euro-Office/de.lproj/Localizable.strings macos/Euro-Office/de.lproj/Localizable.stringsdict
check 0 win-linux/langs/de.ts win-linux/langs/pt_BR.ts
check 1 win-linux/langs/de.ts win-linux/langs/en.ts
check 1 common/loginpage/locale/de.json common/loginpage/locale/en.json
check 1 macos/Euro-Office/de.lproj/Localizable.strings macos/Euro-Office/Base.lproj/Localizable.strings
check 1 common/loginpage/locale/de.json .github/workflows/translations.yml
check 1 win-linux/langs/de.qm
check 1 ''

(( failed )) || echo ok
exit $failed
