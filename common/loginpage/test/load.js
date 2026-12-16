// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// The start page scripts are plain browser scripts that index.html loads one
// after another and that share globals (jQuery, window.utils, ...). This runs
// them unchanged in the test's jsdom window, in the order given.

import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';
import { dirname, join } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { runInThisContext } from 'node:vm';

// (jsdom replaces the global URL, so no new URL(..., import.meta.url) here)
const loginpage = join(dirname(fileURLToPath(import.meta.url)), '..');

export function loadScripts(...paths) {
    for (const path of paths) {
        const file = join(loginpage, path);
        // Runs the script in the global scope, like a <script>, under its
        // file name, so coverage can map it back to the file
        runInThisContext(readFileSync(file, 'utf8'), { filename: pathToFileURL(file).href });
    }
}

// jQuery and src/utils.js, which most scripts build on
export function loadUtils() {
    loadScripts('vendor/jquery/jquery.min.js', 'src/utils.js');
    return window.utils;
}

// The translations (l10n.en, l10n.de, ...), wrapped like the build does for
// the page, which loads them before src/locale.js
export function loadLocales() {
    const { localeScript } = createRequire(import.meta.url)('../build/locales.js');
    runInThisContext('var l10n = l10n || {};\n' + localeScript(join(loginpage, 'locale'), 'l10n'));
}
