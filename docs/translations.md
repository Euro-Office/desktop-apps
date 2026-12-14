<!--
SPDX-FileCopyrightText: 2026 Euro-Office contributors
SPDX-License-Identifier: AGPL-3.0-only
-->

# Translations

The desktop app is translated on [Hosted Weblate](https://hosted.weblate.org/projects/euro-office/). Please translate there instead of opening pull requests against the translation files.

## Translate a string

1. Sign in on [hosted.weblate.org](https://hosted.weblate.org/) and open the [Euro-Office project](https://hosted.weblate.org/projects/euro-office/).
2. To find a string you saw in the app, search the whole project for its English text. The result shows the component, for example *Desktop start page* or *Desktop app (Windows, Linux)*.
3. Pick your language and save the translation. A language that is missing can be added from the component page.

Weblate commits translations after 24 hours and opens or updates a `chore(l10n): update translations` pull request here. Once it is merged the translation ships in the next build.

## What lives where

| What | Files | Where to change it |
|---|---|---|
| Start page and connection error page | `common/loginpage/locale/<lang>.json`, `common/loginpage/noconnect/l10n/<lang>.json` | Weblate, English in `en.json` by pull request |
| Windows and Linux app | `win-linux/langs/<lang>.ts` | Weblate, English by `lupdate` (below) |
| macOS app | `macos/Euro-Office/<lang>.lproj/Localizable.strings`, `Localizable.stringsdict`, `MoveApplication.strings` | Weblate, English in `Base.lproj` by pull request |
| macOS storyboards, installers | `macos/Euro-Office/<lang>.lproj/{Main,Document-Sign,Presentation-Reporter}.strings`, `package/` | Pull request (not on Weblate) |

## For developers

- Start page: add new keys to `en.json` only. The build (`grunt locales` in `common/loginpage/build`) wraps the JSON files into the scripts the page loads.
- Windows and Linux: after changing `tr()` strings, run `lupdate win-linux/src -ts win-linux/langs/*.ts` and commit the `.ts` files. Don't translate in them. The build compiles the `.qm` files from the `.ts` files, they are not committed.
- macOS: add new `NSLocalizedString` keys to `Base.lproj/Localizable.strings` (UTF-8).
- Don't edit other languages' files for strings that are on Weblate: Weblate would overwrite the change or the next translations pull request would conflict.
