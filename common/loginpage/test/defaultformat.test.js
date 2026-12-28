// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

// src/panelsettings.js + src/panelrecent.js: the default save format from
// "settings:init" sets the settings combo and the badges of the new document
// tiles, and "Apply" sends a changed choice back unless an administrator locked it.

import { beforeAll, beforeEach, describe, expect, it } from 'vitest';
import { loadScripts, loadLocales } from './load.js';

let commands = [];

function settingsInit(defaultsaveformat) {
    window.on_native_message('settings:init', JSON.stringify({defaultsaveformat}));
}

function badges() {
    return $('#area-document-creation-grid .document-creation-grid').map((i, grid) =>
        $(grid).find('[data-id]').map((j, tile) => $(tile).find('.format-label').text().trim()).get().join(' ')).get();
}

const $combo = () => $('#opts-default-save-format select');

beforeAll(() => {
    window.AscDesktopEditor = {
        execCommand: (cmd, param) => commands.push([cmd, param]),
        GetCryptoMode: () => 0,
        GetSupportCryptoModes: () => [],
        LocalFileRecents: () => {},
        LocalFileRecovers: () => {},
    };
    window.RendererProcessVariable = {theme: {id: 'theme-light', type: 'light'}};
    window.isSvgIcons = false;
    loadLocales();
    loadScripts('vendor/jquery/jquery.min.js', 'vendor/bootstrap/dropdown.js',
                'vendor/bootstrap-select/js/bootstrap-select.js', 'src/utils.js', 'src/locale.js', 'src/events.js',
                'src/sdk.js', 'src/model.js', 'src/menu.js', 'src/base.js',
                'src/dnd-file-zone.js', 'src/document-creation-grid.js', 'src/panelrecent.js', 'src/panelsettings.js');
    window.sdk = window.AscDesktopEditor;

    $('body').append('<div class="main-column tool-menu"></div><div class="main-column col-center"></div><div id="placeholder"></div>');
    new ControllerRecent().init();
    new ControllerSettings().init();
});

beforeEach(() => {
    commands = [];
    // apply sends nothing without a user name
    $('#sett-box-user > input').val('Alice');
});

describe('the default save format', () => {
    it('renders OOXML tiles until the format is known', () => {
        expect(badges()).toEqual(['DOCX XLSX PPTX PDF']);
    });

    it('takes the format from settings:init for the combo and the tiles', () => {
        settingsInit({format: 'ODF', locked: false});

        expect($('#opts-default-save-format').css('display')).not.toBe('none');
        expect($combo().val()).toBe('ODF');
        expect($combo().prop('disabled')).toBe(false);
        expect(badges()).toEqual(['ODT ODS ODP PDF']);

        // the native side picks the format, the tile only names the editor
        DocumentCreationGrid.handleDocumentSelect('word', $('[data-id="word"]')[0]);
        expect(commands).toContainEqual(['create:new', 'word']);
    });

    it('sends a changed format on apply and updates the tiles', () => {
        settingsInit({format: 'ODF', locked: false});
        $combo().val('OOXML').trigger('change');
        $('#sett-btn-apply').first().trigger('click');

        const apply = commands.find(c => c[0] === 'settings:apply');
        expect(JSON.parse(apply[1]).defaultsaveformat).toBe('OOXML');
        expect(badges()).toEqual(['DOCX XLSX PPTX PDF']);
    });

    it('sends the format only when it changed, so other settings do not store it', () => {
        // clicks Apply and returns the format it sent, if any
        const clickApply = () => {
            commands = [];
            $('#sett-btn-apply').first().prop('disabled', false).trigger('click');
            return JSON.parse(commands.find(c => c[0] === 'settings:apply')[1]).defaultsaveformat;
        };

        settingsInit({format: 'OOXML', locked: false});
        // Apply for some other setting, the format untouched
        expect(clickApply()).toBeUndefined();

        $combo().val('ODF').trigger('change');
        expect(clickApply()).toBe('ODF');

        // ODF is stored now, so applying again has nothing new to send
        expect(clickApply()).toBeUndefined();
    });

    it('disables the combo and sends nothing when the format is locked', () => {
        settingsInit({format: 'ODF', locked: true});

        expect($combo().prop('disabled')).toBe(true);
        expect($('#sett-save-format-managed').css('display')).not.toBe('none');

        $('#sett-btn-apply').first().prop('disabled', false).trigger('click');
        const apply = commands.find(c => c[0] === 'settings:apply');
        expect(apply && JSON.parse(apply[1]).defaultsaveformat).toBeUndefined();
    });
});
