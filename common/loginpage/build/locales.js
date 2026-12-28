// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// The start page translations are JSON files, translated on Weblate
// (https://hosted.weblate.org/projects/euro-office/). This turns a folder of
// them into the script the page loads: one `<target>.<lang> = {...};` per
// file, the language from the file name with "-" as "_" (pt-BR.json -> pt_BR).

const fs = require('fs');
const path = require('path');

function localeScript(dir, target) {
    return fs.readdirSync(dir).filter(f => f.endsWith('.json')).sort().map(f => {
        const lang = path.basename(f, '.json').replaceAll('-', '_');
        const strings = JSON.parse(fs.readFileSync(path.join(dir, f), 'utf8'));
        return `${target}.${lang} = ${JSON.stringify(strings)};\n`;
    }).join('');
}

module.exports = { localeScript };
