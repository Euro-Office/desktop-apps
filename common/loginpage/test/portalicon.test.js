// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// src/panelconnect.js: a cloud's page can send its own icon with
// "portal:login"; the Clouds list shows it instead of the provider icon.

import { beforeAll, beforeEach, describe, expect, it, vi } from 'vitest';
import { loadScripts } from './load.js';

const PORTAL = 'https://cloud.example.com';
const PNG = 'data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNk+M9QDwADhgGAWjR9awAAAABJRU5ErkJggg==';
const SVG = 'data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciLz4=';

let controller;

function fakeDesktopEditor() {
    return {
        execCommand: () => {},
        GetExternalClouds: () => [{
            provider: 'opencloud', name: 'OpenCloud', editorPage: 'regex:/external-[a-z0-9-]+',
            check: {url: 'status.php'},
            icons: {themeLight: {connectionsList: './assets/listicon.svg'},
                    themeDark: {connectionsList: './assets/listicon_dark.svg'}},
        }],
        GetCryptoMode: () => 0,
        GetSupportCryptoModes: () => [],
        setCookie: () => setTimeout(() => window.on_set_cookie && window.on_set_cookie()),
        checkAuth: () => {},
    };
}

function login(fields) {
    window.sdk.fire('on_native_message', ['portal:login',
        JSON.stringify({displayName: 'Alice', domain: PORTAL, provider: 'opencloud', ...fields})]);
}

function listIcons() {
    return $('#idx-sidebar-portals .icon-box img').map((i, el) => el.getAttribute('src')).get();
}

beforeAll(() => {
    window.AscDesktopEditor = fakeDesktopEditor();
    window.isSvgIcons = false;
    loadScripts('vendor/jquery/jquery.min.js', 'vendor/bootstrap/dropdown.js',
                'vendor/bootstrap-select/js/bootstrap-select.js', 'src/utils.js', 'src/locale.js', 'src/events.js',
                'src/sdk.js', 'src/model.js', 'src/menu.js', 'src/base.js', 'src/dialogbase.js',
                'src/panelconnect.js', 'src/dialogconnect.js');
    window.sdk = window.AscDesktopEditor;

    $('body').append('<div class="action-panel"></div><div id="idx-sidebar-portals"></div><div id="placeholder"></div>');
    controller = new ControllerPortals({placeholder: '#idx-sidebar-portals'}).init();
});

beforeEach(() => {
    localStorage.clear();
    controller.collection().empty();
    vi.useRealTimers();
});

describe('utils.fn.portalIcon', () => {
    it('takes inline base64 images', () => {
        expect(utils.fn.portalIcon(PNG)).toBe(PNG);
        expect(utils.fn.portalIcon(SVG)).toBe(SVG);
    });

    it('refuses URLs, other types, markup and oversized values', () => {
        expect(utils.fn.portalIcon('https://cloud.example.com/favicon.svg')).toBeUndefined();
        expect(utils.fn.portalIcon('data:text/html;base64,PGI+')).toBeUndefined();
        expect(utils.fn.portalIcon("data:image/png;base64,AAAA' onerror='alert(1)")).toBeUndefined();
        expect(utils.fn.portalIcon('data:image/svg+xml,<svg onload="alert(1)"/>')).toBeUndefined();
        expect(utils.fn.portalIcon('data:image/png;base64,' + 'A'.repeat(70000))).toBeUndefined();
        expect(utils.fn.portalIcon(undefined)).toBeUndefined();
        expect(utils.fn.portalIcon({})).toBeUndefined();
    });
});

describe('a cloud that sends its own icon', () => {
    it('is listed and kept with that icon', async () => {
        vi.useFakeTimers();
        login({icon: PNG});
        await vi.advanceTimersByTimeAsync(0);

        expect(PortalsStore.get({portal: PORTAL}).icon).toBe(PNG);
        expect(controller.collection().find('name', 'cloud.example.com').icon).toBe(PNG);
        expect(listIcons()).toEqual([PNG]);
    });

    it('updates the icon of a cloud already in the list', () => {
        PortalsStore.keep({portal: PORTAL, provider: 'opencloud', user: 'Alice', email: ''});
        controller.collection().add(new PortalModel(PortalsStore.get({portal: PORTAL})));
        expect(listIcons()).not.toContain(SVG);

        login({icon: SVG});

        expect(PortalsStore.get({portal: PORTAL}).icon).toBe(SVG);
        expect(listIcons()).toEqual([SVG]);
    });

    it('keeps the provider icons when the icon is missing or refused', async () => {
        vi.useFakeTimers();
        login({icon: 'https://cloud.example.com/favicon.svg'});
        await vi.advanceTimersByTimeAsync(0);

        expect(PortalsStore.get({portal: PORTAL}).icon).toBeUndefined();
        expect(listIcons().every(src => src.includes('/providers/opencloud/'))).toBe(true);
        expect(listIcons().length).toBe(2);
    });
});
