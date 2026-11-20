#!/bin/sh
# SPDX-License-Identifier: AGPL-3.0-only
# SPDX-FileCopyrightText: Euro-Office contributors

# Prints one MODIFICATIONS.txt for a bundle: the preamble of the first part,
# then each part from its "Modifications to " line on, separated by a blank
# line. Fails if a part is missing or has no "Modifications to " line.
set -eu
first=1
for part in "$@"; do
  grep -qs '^Modifications to ' "$part" || { echo "error: $part is missing or has no 'Modifications to' line" >&2; exit 1; }
  if [ $first = 1 ]; then sed '/^Modifications to /,$d' "$part"; else echo; fi
  sed -n '/^Modifications to /,$p' "$part"
  first=0
done
