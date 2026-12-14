// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

import { mkdtempSync, readdirSync, readFileSync, writeFileSync } from 'node:fs';
import { createRequire } from 'node:module';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { runInNewContext } from 'node:vm';
import { describe, expect, it } from 'vitest';

const { localeScript } = createRequire(import.meta.url)('../build/locales.js');
const loginpage = join(dirname(fileURLToPath(import.meta.url)), '..');

function run(script, l10n = {}) {
    runInNewContext(script, { l10n });
    return JSON.parse(JSON.stringify(l10n));
}

// left over in some translations, the English string is long gone
const unused = ['settRtlMode', 'textFiles'];

describe('the translations', () => {
    for (const dir of ['locale', 'noconnect/l10n']) {
        const files = readdirSync(join(loginpage, dir)).filter(f => f.endsWith('.json'));

        it(`in ${dir} are flat JSON string maps, English included`, () => {
            expect(files).toContain('en.json');
            for (const f of files) {
                const strings = JSON.parse(readFileSync(join(loginpage, dir, f), 'utf8'));
                expect(Object.values(strings).every(s => typeof s === 'string'), f).toBe(true);
            }
        });

        // a renamed English key would silently leave the translations untranslated
        it(`in ${dir} have no keys that en.json lacks`, () => {
            const read = f => JSON.parse(readFileSync(join(loginpage, dir, f), 'utf8'));
            const known = new Set([...Object.keys(read('en.json')), ...unused]);
            for (const f of files)
                expect(Object.keys(read(f)).filter(k => !known.has(k)), f).toEqual([]);
        });
    }
});

describe('localeScript', () => {
    const dir = mkdtempSync(join(tmpdir(), 'locales-'));
    writeFileSync(join(dir, 'en.json'), JSON.stringify({ hello: 'Hello' }));
    writeFileSync(join(dir, 'pt-BR.json'), JSON.stringify({ hello: 'Olá', quote: "it's \"x\"" }));
    writeFileSync(join(dir, 'zh_CN.json'), JSON.stringify({ hello: '你好' }));
    writeFileSync(join(dir, 'notes.txt'), 'not a translation');

    it('assigns each file to its language, "-" as "_"', () => {
        expect(run(localeScript(dir, 'l10n'))).toEqual({
            en: { hello: 'Hello' },
            pt_BR: { hello: 'Olá', quote: "it's \"x\"" },
            zh_CN: { hello: '你好' },
        });
    });

    it('assigns below a nested target', () => {
        expect(run(localeScript(dir, 'l10n.box'), { box: {} }).box.pt_BR.hello).toBe('Olá');
    });
});
