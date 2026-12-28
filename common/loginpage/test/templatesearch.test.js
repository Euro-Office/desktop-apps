// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// src/paneltemplates.js: typing in the template search shows the templates
// whose title contains the text, in any case and of any type.

import { beforeAll, describe, expect, it, vi } from 'vitest';
import { loadScripts, loadLocales } from './load.js';

let $panel;

const search = text => $('#template-search', $panel).val(text).trigger('input');
const visible = () => $('.table-templates.list .item', $panel).filter((i, el) => el.style.display !== 'none')
    .map((i, el) => $(el).find('.title').text()).get();

beforeAll(async () => {
    window.AscDesktopEditor = {GetCryptoMode: () => 0, LocalFileTemplates: () => {}};
    window.matchMedia ||= () => ({matches: false, addEventListener: () => {}});
    globalThis.fetch = vi.fn(async () => ({json: async () => ({data: [], meta: {pagination: {pageCount: 1}}})}));
    loadLocales();
    loadScripts('vendor/jquery/jquery.min.js', 'src/utils.js', 'src/locale.js', 'src/events.js',
                'src/sdk.js', 'src/model.js', 'src/base.js', 'src/paneltemplates.js');
    window.sdk = window.AscDesktopEditor;

    $('body').append('<div class="main-column tool-menu"></div><div class="main-column col-center"></div>');
    const controller = new ControllerTemplates({}).init();
    $panel = controller.view.$panel;
    $('#idx-templates', $panel).append([['word', 'Business Letter'], ['cell', 'Budget'], ['slide', 'Pitch']]
        .map(([type, title]) => $(`<div class="item" data-type="${type}"><span class="title">${title}</span></div>`)));
});

describe('template search', () => {
    it('matches titles case-insensitively across types', () => {
        search('B');
        expect(visible()).toEqual(['Business Letter', 'Budget']);
        expect($('#search-result', $panel).css('display')).not.toBe('none');
        expect($('#search-no-results', $panel).css('display')).toBe('none');
        expect($('#idx-nav-templates', $panel).css('display')).toBe('none');
    });

    it('shows the no-results message when nothing matches', () => {
        search('xyz');
        expect(visible()).toEqual([]);
        expect($('#search-no-results', $panel).css('display')).not.toBe('none');
    });

    it('falls back to the selected type when the search is empty', () => {
        search('');
        expect(visible()).toEqual(['Business Letter']);
        expect($('#search-result', $panel).css('display')).toBe('none');
        expect($('#idx-nav-templates', $panel).css('display')).not.toBe('none');
    });
});
