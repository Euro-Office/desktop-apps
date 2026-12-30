// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// src/dialogconnect.js, BrowserAuth method "bearerflow": a browser login like
// Login Flow v2 that hands the desktop a revocable Bearer token, with the
// endpoints from the provider's config (here the one of Kibi Connect).

import { afterEach, beforeAll, beforeEach, describe, expect, it, vi } from 'vitest';
import { loadScripts } from './load.js';

const PORTAL = 'https://acme.kibi.de';

const AUTH = {
    type: 'bearerflow',
    start: '/api/v2/auth/eurooffice-desktop/flow',
    revoke: '/api/v2/auth/eurooffice-desktop/token',
};

let commands, requests, answers, nativeHandler;

// answers AscSimpleRequest calls from a table: path -> response or function
function fakeRequest(opts) {
    requests.push(opts);
    const path = opts.url.replace(/^https?:\/\/[^/]+/, '');
    let answer = answers[path];
    typeof answer == 'function' && (answer = answer(opts));
    if ( answer === 'network-error' ) opts.error({statusCode: 0});
    else if ( answer ) opts.complete({responseStatus: answer.status, responseText: JSON.stringify(answer.body || {})});
}

const started = (overrides = {}) => ({status: 200, body: Object.assign({
    poll: {token: 'p'.repeat(64), endpoint: PORTAL + '/api/v2/auth/eurooffice-desktop/poll'},
    login: PORTAL + '/eurooffice-desktop/connect/' + 'f'.repeat(40),
}, overrides)});

beforeAll(() => {
    commands = [];
    requests = [];
    answers = {};
    window.AscDesktopEditor = {
        execCommand: (cmd, param) => commands.push([cmd, param]),
        GetExternalClouds: () => [{provider: 'kibi', name: 'Kibi Connect', auth: AUTH}],
        GetCryptoMode: () => 0,
        GetSupportCryptoModes: () => [],
    };
    window.AscSimpleRequest = {createRequest: opts => fakeRequest(opts)};
    window.isSvgIcons = false;
    loadScripts('vendor/jquery/jquery.min.js', 'vendor/bootstrap/dropdown.js',
                'vendor/bootstrap-select/js/bootstrap-select.js', 'src/utils.js', 'src/locale.js', 'src/events.js',
                'src/sdk.js', 'src/model.js', 'src/menu.js', 'src/base.js', 'src/dialogbase.js',
                'src/panelconnect.js', 'src/dialogconnect.js');
    window.sdk = window.AscDesktopEditor;
});

beforeEach(() => {
    commands = [];
    requests = [];
    answers = {};
    vi.useFakeTimers();
});

afterEach(() => {
    vi.useRealTimers();
});

describe('BrowserAuth "bearerflow"', () => {
    it('opens the approval page, polls and resolves with a Bearer authorization', async () => {
        let polls = 0;
        answers['/api/v2/auth/eurooffice-desktop/flow'] = started();
        answers['/api/v2/auth/eurooffice-desktop/poll'] = () => ++polls < 3
            ? {status: 404, body: {status: 'pending'}}
            : {status: 200, body: {status: 'approved', token: 'kbc_secret', login: 'jana@acme.de'}};

        const flow = BrowserAuth.method('bearerflow').login(PORTAL, AUTH);
        const result = vi.fn();
        flow.promise.then(result);
        await vi.advanceTimersByTimeAsync(7000);

        expect(commands[0][0]).toBe('auth:browser:open');
        expect(JSON.parse(commands[0][1]).url).toBe(PORTAL + '/eurooffice-desktop/connect/' + 'f'.repeat(40));
        expect(requests[0]).toMatchObject({url: PORTAL + '/api/v2/auth/eurooffice-desktop/flow', method: 'POST'});
        expect(requests[1].body).toBe('token=' + 'p'.repeat(64));
        expect(result).toHaveBeenCalledWith({login: 'jana@acme.de', authorization: 'Bearer kbc_secret'});
    });

    it('stops when the person declines or the flow expired on the server', async () => {
        answers['/api/v2/auth/eurooffice-desktop/flow'] = started();
        answers['/api/v2/auth/eurooffice-desktop/poll'] = {status: 410, body: {status: 'gone'}};

        const rejected = vi.fn();
        BrowserAuth.method('bearerflow').login(PORTAL, AUTH).promise.catch(rejected);
        await vi.advanceTimersByTimeAsync(3000);

        expect(rejected).toHaveBeenCalledWith({status: 'error', error: 'declined'});
    });

    it('never polls a host other than the portal', async () => {
        answers['/api/v2/auth/eurooffice-desktop/flow'] = started({
            poll: {token: 'p'.repeat(64), endpoint: 'https://evil.example/poll'}});

        const rejected = vi.fn();
        BrowserAuth.method('bearerflow').login(PORTAL, AUTH).promise.catch(rejected);
        await vi.advanceTimersByTimeAsync(3000);

        expect(rejected).toHaveBeenCalledWith({status: 'error', error: 'foreign host'});
        expect(commands).toHaveLength(0);
        expect(requests).toHaveLength(1);
    });

    it('keeps https when a proxy hands out http addresses', async () => {
        answers['/api/v2/auth/eurooffice-desktop/flow'] = started({
            poll: {token: 'p'.repeat(64), endpoint: 'http://acme.kibi.de/api/v2/auth/eurooffice-desktop/poll'},
            login: 'http://acme.kibi.de/eurooffice-desktop/connect/x'});
        answers['/api/v2/auth/eurooffice-desktop/poll'] = {status: 404};

        BrowserAuth.method('bearerflow').login(PORTAL, AUTH);
        await vi.advanceTimersByTimeAsync(2500);

        expect(JSON.parse(commands[0][1]).url).toMatch(/^https:/);
        expect(requests[1].url).toMatch(/^https:/);
    });

    it('is refused, not unsupported, when the tenant has office switched off', async () => {
        answers['/api/v2/auth/eurooffice-desktop/flow'] = {status: 403, body: {reason: 'office_disabled'}};

        const rejected = vi.fn();
        BrowserAuth.method('bearerflow').login(PORTAL, AUTH).promise.catch(rejected);
        await vi.advanceTimersByTimeAsync(0);

        expect(rejected).toHaveBeenCalledWith({status: 'error', error: 'refused'});
    });

    it('stops polling when canceled', async () => {
        answers['/api/v2/auth/eurooffice-desktop/flow'] = started();
        answers['/api/v2/auth/eurooffice-desktop/poll'] = {status: 404};

        const flow = BrowserAuth.method('bearerflow').login(PORTAL, AUTH);
        await vi.advanceTimersByTimeAsync(2500);
        const before = requests.length;
        flow.cancel();
        await vi.advanceTimersByTimeAsync(10000);

        expect(requests.length).toBe(before);
    });

    it('revokes the token with its own Authorization header', () => {
        answers['/api/v2/auth/eurooffice-desktop/token'] = {status: 204};

        BrowserAuth.method('bearerflow').revoke(PORTAL, 'Bearer kbc_secret', AUTH);

        expect(requests[0]).toMatchObject({
            url: PORTAL + '/api/v2/auth/eurooffice-desktop/token',
            method: 'DELETE',
            headers: {'Accept': 'application/json', 'Authorization': 'Bearer kbc_secret'},
        });
    });

    it('falls back to the in-app login when the config names no portal path', async () => {
        for (const start of [undefined, 'https://evil.example/flow', '//evil.example/flow', 'flow']) {
            const rejected = vi.fn();
            BrowserAuth.method('bearerflow').login(PORTAL, {type: 'bearerflow', start}).promise.catch(rejected);
            await vi.advanceTimersByTimeAsync(0);

            expect(rejected).toHaveBeenCalledWith({status: 'unsupported'});
        }
        expect(requests).toHaveLength(0);
    });

    it('revokes nothing without a revoke path in the config', () => {
        BrowserAuth.method('bearerflow').revoke(PORTAL, 'Bearer kbc_secret', {type: 'bearerflow'});
        BrowserAuth.method('bearerflow').revoke(PORTAL, 'Bearer kbc_secret', undefined);

        expect(requests).toHaveLength(0);
    });
});

describe('logout', () => {
    beforeAll(() => {
        window.config.portals.update();
    });

    const revoke = msg => window.on_native_message('auth:browser:revoke', JSON.stringify(msg));

    it('revokes with the endpoint of the provider the native side names', () => {
        revoke({portal: PORTAL, provider: 'kibi', type: 'bearerflow', authorization: 'Bearer kbc_secret'});

        expect(requests[0]).toMatchObject({url: PORTAL + AUTH.revoke, method: 'DELETE'});
    });

    it('finds the provider by its auth type when an older build names none', () => {
        revoke({portal: PORTAL, type: 'bearerflow', authorization: 'Bearer kbc_secret'});

        expect(requests[0]).toMatchObject({url: PORTAL + AUTH.revoke, method: 'DELETE'});
    });
});
