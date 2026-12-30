// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// src/dialogconnect.js, BrowserAuth method "loginflow2" (Nextcloud Login Flow
// v2): login and poll URLs must be on the portal's host.

import { afterEach, beforeAll, beforeEach, describe, expect, it, vi } from 'vitest';
import { loadScripts } from './load.js';

const PORTAL = 'https://cloud.example.com';

let commands = [], requests, startAnswer;

function fakeRequest(opts) {
    requests.push(opts);
    if ( opts.url.endsWith('/index.php/login/v2') )
        opts.complete({responseStatus: 200, responseText: JSON.stringify(startAnswer)});
    else
    if ( opts.url.endsWith('/login/v2/poll') )
        opts.complete({responseStatus: 200, responseText: JSON.stringify({loginName: 'alice', appPassword: 'secret'})});
}

const flow = (host) => ({
    poll: {token: 'tok', endpoint: host + '/login/v2/poll'},
    login: host + '/login/v2/flow/x',
});

beforeAll(() => {
    window.AscDesktopEditor = {
        execCommand: (cmd, param) => commands.push([cmd, param]),
        GetExternalClouds: () => [],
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
    vi.useFakeTimers();
});

afterEach(() => {
    vi.useRealTimers();
});

describe('BrowserAuth "loginflow2"', () => {
    it('logs in when Nextcloud names the portal itself', async () => {
        startAnswer = flow(PORTAL);
        const result = vi.fn();
        BrowserAuth.method('loginflow2').login(PORTAL).promise.then(result);
        await vi.advanceTimersByTimeAsync(2500);

        expect(commands[0][0]).toBe('auth:browser:open');
        expect(result).toHaveBeenCalledWith({login: 'alice', authorization: 'Basic ' + btoa('alice:secret')});
    });

    it('falls back to the in-app login when Nextcloud names another host', async () => {
        // e.g. "overwritehost" set to a name other than the one typed
        startAnswer = flow('https://nextcloud.internal');
        const rejected = vi.fn();
        BrowserAuth.method('loginflow2').login(PORTAL).promise.catch(rejected);
        await vi.advanceTimersByTimeAsync(2500);

        expect(rejected).toHaveBeenCalledWith({status: 'unsupported'});
        expect(commands).toHaveLength(0);
        expect(requests).toHaveLength(1);
    });

    it('accepts https addresses for an http portal on the same host', async () => {
        // "overwriteprotocol" => "https" behind a TLS proxy
        startAnswer = flow('https://cloud.example.com');
        const result = vi.fn();
        BrowserAuth.method('loginflow2').login('http://cloud.example.com').promise.then(result);
        await vi.advanceTimersByTimeAsync(2500);

        expect(requests[1].url).toBe('https://cloud.example.com/login/v2/poll');
        expect(result).toHaveBeenCalled();
    });

    it('treats another port as another host', async () => {
        startAnswer = flow('https://cloud.example.com:8443');
        const rejected = vi.fn();
        BrowserAuth.method('loginflow2').login(PORTAL).promise.catch(rejected);
        await vi.advanceTimersByTimeAsync(0);

        expect(rejected).toHaveBeenCalledWith({status: 'unsupported'});
    });
});
