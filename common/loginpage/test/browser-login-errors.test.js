// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// src/dialogconnect.js: the connect dialog tells why a login with the system
// browser failed.

import { beforeAll, beforeEach, describe, expect, it, vi } from 'vitest';
import { loadScripts } from './load.js';

const PORTAL = 'https://acme.example.com';

let commands = [], flowAnswer;

// answers the start page's AscSimpleRequest calls: the status check, then the flow start
function fakeRequest(opts) {
    if ( opts.url.endsWith('/status') )
        opts.complete({responseStatus: 200, responseText: '{}'}, 'success');
    else
    if ( opts.url.endsWith('/flow') )
        opts.complete({responseStatus: flowAnswer.status, responseText: JSON.stringify(flowAnswer.body || {})});
}

beforeAll(() => {
    window.AscDesktopEditor = {
        execCommand: (cmd, param) => commands.push([cmd, param]),
        GetExternalClouds: () => [{
            provider: 'acme', name: 'Acme', check: {url: '/status'},
            auth: {type: 'bearerflow', start: '/flow', revoke: '/token'},
        }],
        GetCryptoMode: () => 0,
        GetSupportCryptoModes: () => [],
        setCookie: () => setTimeout(() => window.on_set_cookie && window.on_set_cookie()),
        checkAuth: () => {},
    };
    window.AscSimpleRequest = {createRequest: opts => fakeRequest(opts)};
    window.isSvgIcons = false;
    loadScripts('vendor/jquery/jquery.min.js', 'vendor/bootstrap/dropdown.js',
                'vendor/bootstrap-select/js/bootstrap-select.js', 'src/utils.js', 'src/locale.js', 'src/events.js',
                'src/sdk.js', 'src/model.js', 'src/menu.js', 'src/base.js', 'src/dialogbase.js',
                'src/panelconnect.js', 'src/dialogconnect.js');
    window.sdk = window.AscDesktopEditor;
    HTMLDialogElement.prototype.showModal ||= function() { this.setAttribute('open', ''); };

    $('body').append('<div class="action-panel"></div><div id="sidebar"></div><div id="placeholder"></div>');
    new ControllerPortals({}).init();
});

beforeEach(() => {
    localStorage.clear();
    commands = [];
    $('dialog').remove();
});

async function connect() {
    PortalsStore.keep({portal: 'https://other.example.com', provider: 'acme', user: 'bob', email: ''});
    $('<button class="login">').appendTo('body').trigger('click');
    await vi.advanceTimersByTimeAsync(0);

    const $dlg = $('dialog');
    $dlg.find('select').val('acme');
    $dlg.find('#auth-portal').val(PORTAL);
    $dlg.find('#btn-next').trigger('click');
    await vi.advanceTimersByTimeAsync(500);
    return $dlg;
}

describe('a failed login with the system browser', () => {
    it('says that the cloud refuses the desktop login', async () => {
        vi.useFakeTimers();
        try {
            flowAnswer = {status: 403, body: {reason: 'office_disabled'}};
            const $dlg = await connect();

            expect($dlg.find('#auth-error').text()).toBe(utils.Lang.errBrowserLoginRefused);
            expect(commands.map(c => c[0])).not.toContain('auth:browser:open');
        } finally {
            vi.useRealTimers();
        }
    });

    it('keeps the general text for other errors', async () => {
        vi.useFakeTimers();
        try {
            flowAnswer = {status: 200, body: {login: PORTAL + '/connect', poll: {token: 't', endpoint: 'https://evil.example/poll'}}};
            const $dlg = await connect();

            expect($dlg.find('#auth-error').text()).toBe(utils.Lang.errBrowserLogin);
        } finally {
            vi.useRealTimers();
        }
    });
});
