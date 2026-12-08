// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// src/paneltemplates.js: cloud templates without file data are left out
// instead of breaking the list.

import { beforeAll, describe, expect, it, vi } from 'vitest';
import { loadScripts } from './load.js';

const form = (id, name, file) => ({id, attributes: {
    name_form: name, template_desc: '',
    form_exts: {data: [{attributes: {ext: 'docx'}}]},
    ...(file !== undefined && {file_oform: file}),
}});

let controller;

beforeAll(async () => {
    window.AscDesktopEditor = {GetCryptoMode: () => 0, LocalFileTemplates: () => {}};
    window.matchMedia ||= () => ({matches: false, addEventListener: () => {}});
    globalThis.fetch = vi.fn(async () => ({json: async () => ({
        data: [
            form(1, 'no file', {data: null}),
            form(2, 'no file object'),
            form(3, 'letter', {data: [{attributes: {url: 'https://templates.example.com/letter.docx', size: 42}}]}),
        ],
        meta: {pagination: {pageCount: 1}},
    })}));
    loadScripts('vendor/jquery/jquery.min.js', 'src/utils.js', 'src/locale.js', 'src/events.js',
                'src/sdk.js', 'src/model.js', 'src/base.js', 'src/paneltemplates.js');
    window.sdk = window.AscDesktopEditor;

    $('body').append('<div class="main-column tool-menu"></div><div class="main-column col-center"></div>');
    controller = new ControllerTemplates({}).init();
    await vi.waitFor(() => expect(fetch).toHaveBeenCalled());
    await new Promise(r => setTimeout(r));
});

describe('cloud templates', () => {
    it('lists only templates with file data', () => {
        const cloud = controller.templates.items.filter(t => t.isCloud);
        expect(cloud.map(t => t.uid)).toEqual([3]);
        expect(cloud[0].path).toBe('https://templates.example.com/letter.docx');
        expect(cloud[0].size).toBe(42);
    });
});
