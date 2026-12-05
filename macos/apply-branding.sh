#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-only
# SPDX-FileCopyrightText: Euro-Office contributors

# Patches the macOS app's copyright/bundle-name text for the brand being
# built, driven by the same COMPANY_NAME/PRODUCT_NAME values Windows/Linux's
# CI matrix already uses. Run before xcodebuild.
#
# NSHumanReadableCopyright reads "Euro-Office is based on the original
# ONLYOFFICE software developed by Ascensio System SIA" (translated into 43
# languages, company name left untranslated per the established convention)
# - replace the company-name token with --company-name.
#
# CFBundleName is still the never-fixed "ONLYOFFICE" leftover in the locale
# overrides - replace it with --product-name. Running this unconditionally
# for every brand (including euro-office) finally fixes that bug there too,
# not just for a branded build.
#
# Safe to run repeatedly - a substring that's already been replaced (e.g.
# euro-office's own company name, already "Euro-Office") is a no-op replace.
#
# --version optionally sets CFBundleShortVersionString (the "About" dialog's
# visible version, read by ASCAboutController.m). Unlike CFBundleVersion
# (which already has its own auto-increment build-phase script) this key was
# a static, hand-typed literal nothing ever touched, and drifted stale - if
# omitted, whatever's currently committed in Info.plist is left as-is.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
RESOURCES_DIR="${SCRIPT_DIR}/Euro-Office/Resources/Euro-Office-arm"

COMPANY_NAME=""
PRODUCT_NAME=""
VERSION=""
BUNDLE_VERSION=""
UPDATE_FEED_URL=""
UPDATE_PUBLIC_KEY=""

usage() {
    cat <<EOF
Usage: $(basename "$0") --company-name <name> --product-name <name> [--version <version>]
       [--bundle-version <version>] [--update-feed-url <url> --update-public-key <key>]

Required:
  --company-name <name>   Replaces "Euro-Office" in NSHumanReadableCopyright.
  --product-name <name>   Replaces "ONLYOFFICE" in CFBundleName, and "Euro-Office"
                           in the camera/microphone/Bluetooth permission texts.

Optional:
  --version <version>     Sets CFBundleShortVersionString (e.g. "9.3.1").
                           Left unchanged if omitted.
  --bundle-version <v>    Sets CFBundleVersion, the version Sparkle compares
                          with the feed's (e.g. "9.3.8rc.1"). The Xcode build
                          only counts up plain numbers, so this one is kept.
  --update-feed-url <url> Sparkle appcast (SUFeedURL). Together with
  --update-public-key <key>
                          the base64 EdDSA key (SUPublicEDKey) its updates are
                          signed with, this turns on in-app updates.
EOF
}

while [ $# -gt 0 ]; do
    case "$1" in
        --company-name) COMPANY_NAME="$2"; shift 2 ;;
        --product-name) PRODUCT_NAME="$2"; shift 2 ;;
        --version) VERSION="$2"; shift 2 ;;
        --bundle-version) BUNDLE_VERSION="$2"; shift 2 ;;
        --update-feed-url) UPDATE_FEED_URL="$2"; shift 2 ;;
        --update-public-key) UPDATE_PUBLIC_KEY="$2"; shift 2 ;;
        -h|--help) usage; exit 0 ;;
        *) echo "error: unknown argument: $1" 1>&2; usage 1>&2; exit 1 ;;
    esac
done

if [ -z "${COMPANY_NAME}" ] || [ -z "${PRODUCT_NAME}" ]; then
    echo "error: --company-name and --product-name are required." 1>&2
    usage 1>&2
    exit 1
fi

if { [ -n "${UPDATE_FEED_URL}" ] && [ -z "${UPDATE_PUBLIC_KEY}" ]; } \
   || { [ -z "${UPDATE_FEED_URL}" ] && [ -n "${UPDATE_PUBLIC_KEY}" ]; }; then
    echo "error: --update-feed-url and --update-public-key go together." 1>&2
    exit 1
fi

echo "==> Applying branding: company=\"${COMPANY_NAME}\" product=\"${PRODUCT_NAME}\"${VERSION:+ version=\"${VERSION}\"}"

INFO_PLIST="${RESOURCES_DIR}/Info.plist"
if [ -f "${INFO_PLIST}" ]; then
    current="$(/usr/libexec/PlistBuddy -c "Print :NSHumanReadableCopyright" "${INFO_PLIST}")"
    replaced="${current//Euro-Office/${COMPANY_NAME}}"
    /usr/libexec/PlistBuddy -c "Set :NSHumanReadableCopyright ${replaced}" "${INFO_PLIST}"

    # Permission-prompt text names the app; committed default says "Euro-Office".
    for key in NSBluetoothAlwaysUsageDescription NSBluetoothPeripheralUsageDescription \
               NSCameraUsageDescription NSMicrophoneUsageDescription; do
        current="$(/usr/libexec/PlistBuddy -c "Print :${key}" "${INFO_PLIST}" 2>/dev/null)" || continue
        replaced="${current//Euro-Office/${PRODUCT_NAME}}"
        /usr/libexec/PlistBuddy -c "Set :${key} ${replaced}" "${INFO_PLIST}"
    done

    if [ -n "${VERSION}" ]; then
        /usr/libexec/PlistBuddy -c "Set :CFBundleShortVersionString ${VERSION}" "${INFO_PLIST}"
    fi

    if [ -n "${BUNDLE_VERSION}" ]; then
        /usr/libexec/PlistBuddy -c "Set :CFBundleVersion ${BUNDLE_VERSION}" "${INFO_PLIST}"
    fi

    if [ -n "${UPDATE_FEED_URL}" ]; then
        for kv in "SUFeedURL=${UPDATE_FEED_URL}" "SUPublicEDKey=${UPDATE_PUBLIC_KEY}"; do
            /usr/libexec/PlistBuddy -c "Delete :${kv%%=*}" "${INFO_PLIST}" 2>/dev/null || true
            /usr/libexec/PlistBuddy -c "Add :${kv%%=*} string ${kv#*=}" "${INFO_PLIST}"
        done
    fi
fi

count=0
for strings_file in "${RESOURCES_DIR}"/*.lproj/InfoPlist.strings; do
    [ -f "${strings_file}" ] || continue

    python3 - "${strings_file}" "${COMPANY_NAME}" "${PRODUCT_NAME}" <<'PYEOF'
import re
import sys

path, company_name, product_name = sys.argv[1], sys.argv[2], sys.argv[3]
with open(path, "r", encoding="utf-8") as f:
    text = f.read()

def sub_value(text, key, old, new):
    pattern = re.compile(
        r'("' + re.escape(key) + r'"\s*=\s*")([^"]*)(";)'
    )
    def repl(m):
        return m.group(1) + m.group(2).replace(old, new) + m.group(3)
    return pattern.sub(repl, text)

text = sub_value(text, "NSHumanReadableCopyright", "Euro-Office", company_name)
text = sub_value(text, "CFBundleName", "ONLYOFFICE", product_name)

with open(path, "w", encoding="utf-8") as f:
    f.write(text)
PYEOF

    count=$((count + 1))
done

echo "Patched Info.plist and ${count} InfoPlist.strings files."
