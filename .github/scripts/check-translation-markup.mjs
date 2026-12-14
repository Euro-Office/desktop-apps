#!/usr/bin/env node
// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// Usage: check-translation-markup.mjs <base-ref> <head-ref> < changed translation paths
// Fails when a translation changed between the refs has markup (HTML and underscore template tags,
// a quote followed by an attribute, on*= handlers, javascript: URLs) that neither its English string nor its old translation in <base-ref> has,
// like Weblate's "XML markup" check. Unchanged strings are not checked.

import { execFileSync } from 'node:child_process';
import { realpathSync } from 'node:fs';
import { fileURLToPath } from 'node:url';

const markup = /<[a-z!/?%][^>]*>?|%>|["'][^"'<>]*?\b[a-z][a-z-]*\s*=|javascript:|\bon[a-z]+\s*=/gi;

const tokens = (value) =>
  typeof value === 'string' ? value.match(markup)?.map((t) => t.toLowerCase().replace(/\s+/g, ' ')) ?? [] : [];

const flatten = (object, prefix = '', out = Object.create(null)) => {
  for (const [key, value] of Object.entries(object ?? {})) {
    if (value && typeof value === 'object') flatten(value, `${prefix}${key}.`, out);
    else if (prefix + key in out) throw new Error(`duplicate key ${prefix + key}`);
    else out[prefix + key] = value;
  }
  return out;
};

export function newMarkup(source, base, translated) {
  const [s, b, t] = [source, base, translated].map((o) => flatten(o));
  const found = [];
  for (const [key, value] of Object.entries(t)) {
    if (value === b[key]) continue;
    const allowed = new Set([...tokens(s[key]), ...tokens(b[key])]);
    const added = tokens(value).filter((token) => !allowed.has(token));
    if (added.length) found.push({ key, added: [...new Set(added)] });
  }
  return found;
}

const show = (ref, path, stderr = 'inherit') =>
  JSON.parse(execFileSync('git', ['show', `${ref}:${path}`], { encoding: 'utf8', maxBuffer: 1 << 26, stdio: ['ignore', 'pipe', stderr] }));

// a new language has no base file yet
const showOrEmpty = (ref, path) => {
  try {
    return show(ref, path, 'ignore');
  } catch {
    return {};
  }
};

if (realpathSync(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const [baseRef, headRef] = process.argv.slice(2);
  const paths = (await new Response(process.stdin).text()).split('\n').filter(Boolean);
  let failed = false;
  for (const path of paths) {
    const english = path.replace(/[^/]+\.json$/, 'en.json');
    for (const { key, added } of newMarkup(showOrEmpty(baseRef, english), showOrEmpty(baseRef, path), show(headRef, path))) {
      console.log(`::error file=${path}::${key} adds markup the English string does not have: ${added.join(' ')}`);
      failed = true;
    }
  }
  process.exit(failed ? 1 : 0);
}
