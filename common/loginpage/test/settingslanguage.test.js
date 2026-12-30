// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

import { expect, it } from 'vitest';
import { loadScripts } from './load.js';

it('translates the restart-only settings without losing the asterisks', () => {
    window.RendererProcessVariable = {theme: {id: 'theme-light', type: 'light'}};
    loadScripts('vendor/jquery/jquery.min.js', 'src/utils.js', 'src/locale.js', 'locale/fr.js',
                'src/events.js', 'src/base.js', 'src/panelsettings.js');
    $('body').append('<div class="main-column tool-menu"></div><div class="main-column col-center"></div>');
    new ControllerSettings().view.render();

    utils.Lang.change('fr');
    expect($('label[for="sett-gpu-mode"]').text()).toBe(utils.Lang.settGpuUseMode + ' *');
    expect($('label[for="sett-use-ai"]').text()).toBe(utils.Lang.settUseAI + ' *');
});
