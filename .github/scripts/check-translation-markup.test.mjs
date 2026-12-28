// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import { mkdtempSync, mkdirSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { newMarkup } from './check-translation-markup.mjs';

const source = { bold: 'Press <b>Save</b>', plain: 'Save', link: 'Open', mobile: { text: 'Line<br>break' } };
const base = { bold: 'Drücke <b>Speichern</b>', plain: 'Speichern', link: 'Öffnen', mobile: { text: 'Zeile<br>Umbruch' } };
const check = (translated) => newMarkup(source, base, { ...base, ...translated });

// markup from the English string or the old translation, case and unchanged strings pass
assert.deepEqual(check({ bold: '<B>Sichern</B> drücken', mobile: { text: 'Neue<br>Zeile' } }), []);
assert.deepEqual(newMarkup({ a: 'x' }, { a: '<img src=x onerror=alert(1)>' }, { a: '<img src=x onerror=alert(1)>' }), []);
assert.deepEqual(newMarkup({ a: 'Error. Retry' }, { a: 'Fehler.<br>Neu' }, { a: 'Fehler.<br>Nochmal' }), []);

// new markup fails, also in nested mobile files and new languages without a base file
assert.deepEqual(check({ plain: '<script>alert(1)</script>' }), [{ key: 'plain', added: ['<script>', '</script>'] }]);
assert.deepEqual(check({ bold: '<b onmouseover="alert(1)">Speichern</b>' }), [{ key: 'bold', added: ['<b onmouseover="alert(1)">'] }]);
assert.deepEqual(check({ link: '<a href="javascript:alert(1)">Öffnen</a>' }).map((f) => f.key), ['link']);
assert.deepEqual(check({ mobile: { text: 'Zeile<img src=x onerror=alert(1)' } }), [{ key: 'mobile.text', added: ['<img src=x onerror=alert(1)'] }]);
assert.deepEqual(check({ plain: '" onfocus="alert(1)' }), [{ key: 'plain', added: ['" onfocus='] }]);
assert.deepEqual(check({ plain: 'Suchen" style="position:fixed' }), [{ key: 'plain', added: ['" style='] }]);
assert.deepEqual(check({ plain: "Suchen' data-x='1" }), [{ key: 'plain', added: ["' data-x="] }]);
assert.deepEqual(check({ plain: '<%= alert(1) %>' }), [{ key: 'plain', added: ['<%= alert(1) %>'] }]);
assert.deepEqual(check({ plain: 'Speichern %>' }), [{ key: 'plain', added: ['%>'] }]);
assert.deepEqual(check({ plain: 'javascript:alert(1)' }), [{ key: 'plain', added: ['javascript:'] }]);
assert.deepEqual(newMarkup(source, {}, { plain: 'Speichern', bold: '<i>x</i>' }), [{ key: 'bold', added: ['<i>', '</i>'] }]);
assert.throws(() => newMarkup(source, base, { 'a.b': 'x', a: { b: '<img src=x onerror=alert(1)>' } }), /duplicate key a\.b/);
assert.deepEqual(check(JSON.parse('{"__proto__": "<img src=x onerror=alert(1)>"}')).map((f) => f.key), ['__proto__']);

// the command line reads both refs from git and fails on new markup
const repo = mkdtempSync(join(tmpdir(), 'markup-'));
const git = (...args) => spawnSync('git', ['-C', repo, '-c', 'user.name=t', '-c', 'user.email=t@t', '-c', 'commit.gpgsign=false', ...args], { encoding: 'utf8' }).stdout.trim();
const commit = (files) => {
  for (const [name, value] of Object.entries(files)) writeFileSync(join(repo, 'apps/x/main/locale', name), JSON.stringify(value));
  git('add', '.');
  git('commit', '-qm', 'files');
  return git('rev-parse', 'HEAD');
};
const cli = (paths, ...refs) =>
  spawnSync(process.execPath, [fileURLToPath(new URL('./check-translation-markup.mjs', import.meta.url)), ...refs], { cwd: repo, input: paths, encoding: 'utf8' });
git('init', '-q');
mkdirSync(join(repo, 'apps/x/main/locale'), { recursive: true });
const before = commit({ 'en.json': source, 'de.json': base });
const safe = commit({ 'de.json': { ...base, bold: 'Neu <b>Speichern</b>' } });
const unsafe = commit({ 'de.json': { ...base, plain: '<img src=x onerror=alert(1)>' } });
assert.equal(cli('apps/x/main/locale/de.json\n', before, safe).status, 0);
const result = cli('apps/x/main/locale/de.json\n', before, unsafe);
assert.equal(result.status, 1);
assert.match(result.stdout, /::error file=apps\/x\/main\/locale\/de\.json::plain adds markup/);
assert.notEqual(cli('apps/x/main/locale/fr.json\n', before, unsafe).status, 0);

console.log('ok');
