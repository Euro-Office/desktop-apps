/*
 * Copyright (C) Ascensio System SIA, 2009-2026
 *
 * This program is a free software product. You can redistribute it and/or
 * modify it under the terms of the GNU Affero General Public License (AGPL)
 * version 3 as published by the Free Software Foundation, together with the
 * additional terms provided in the LICENSE file.
 *
 * This program is distributed WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. For
 * details, see the GNU AGPL at: https://www.gnu.org/licenses/agpl-3.0.html
 *
 * You can contact Ascensio System SIA by email at info@onlyoffice.com
 * or by postal mail at 20A-6 Ernesta Birznieka-Upisha Street, Riga,
 * LV-1050, Latvia, European Union.
 *
 * The interactive user interfaces in modified versions of the Program
 * are required to display Appropriate Legal Notices in accordance with
 * Section 5 of the GNU AGPL version 3.
 *
 * No trademark rights are granted under this License.
 *
 * All non-code elements of the Product, including illustrations,
 * icon sets, and technical writing content, are licensed under the
 * Creative Commons Attribution-ShareAlike 4.0 International License:
 * https://creativecommons.org/licenses/by-sa/4.0/legalcode
 *
 * This license applies only to such non-code elements and does not
 * modify or replace the licensing terms applicable to the Program's
 * source code, which remains licensed under the GNU Affero General
 * Public License v3.
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 */

/*
 * SPDX-FileCopyrightText: Euro-Office contributors
 * Modified by Euro-Office contributors, see MODIFICATIONS.txt
 */

var l10n = l10n || {};

function loadLocale(lang) {
    // if ( lang != 'en' ) 
    {
        for ( let i in l10n[lang] ) {
            utils.Lang[i] = l10n[lang][i];
        }

        // utils.Lang.id = lang;
    }
};

function correctLang(lang) {
    return lang.replaceAll('-', '_');
}

function translate(str, lang) {
    let _l = correctLang(lang);
    !l10n[_l] && (_l = /^\w{2}/.exec(lang)[0]);
    return !!l10n[_l] ? l10n[_l][str] : undefined;
};

function changelang(lang) {
    let _applytohtml = l => {
        let newtr = Object.assign({}, l10n.en, l10n[l]);
        let elems = Array.from(document.querySelectorAll('[l10n]'));

        for (const [key, value] of Object.entries(utils.Lang)) {
            if ( !!newtr[key] ) {
                const _node = document.querySelectorAll(`[l10n=${key}]`)
                if ( _node.length ) {
                    _node[0].innerHTML = newtr[key];
                    continue;
                }

                let _i = -1;
                elems.every( (el, index) => {
                    if (el.innerHTML.length && !/<[^>]+>/.test(el.innerHTML)) {
                        if ( (el.innerHTML === value || el.innerHTML === l10n.en[key]) ) {
                            $(el).text(newtr[key]);
                            _i = index;
                        }
                    }

                    return true;
                })

                if ( !(_i < 0) ) elems.splice(_i, 1);
            }
        }
    }

    if ( lang ) {
        let old = utils.Lang.id;
        lang = correctLang(lang);
        utils.Lang.id = lang;

        if ( l10n[lang] ) {
            _applytohtml(lang);
            loadLocale(lang);
        } else {
            let _code = /^\w{2}/.exec(lang)[0];

            for (let l in l10n) {
                if ( l.substring(0,2) == _code ) {
                    _applytohtml(l);
                    loadLocale(l);
                    break;
                }
            }
        }

        CommonEvents.fire('lang:changed', [old,lang]);
    }
};

function is_lang_rtl(code) {
    const langs = ['ar', 'he', 'ur'];
    for (const l of langs) {
        if (code.startsWith(l))
            return true;
    }

    return false;
}

+function mixLocale(lang) {
    utils.Lang = Object.assign({}, l10n.en);
    utils.Lang.tr = translate;
    utils.Lang.change = changelang;
    utils.Lang.isLangRTL = is_lang_rtl;

    if ( lang ) {
        lang = correctLang(lang);
        utils.Lang.id = lang;

        if ( l10n[lang] )
            loadLocale(lang);
        else {
            let _code = /^\w{2}/.exec(lang)[0];

            for (let l in l10n) {
                if ( l.substring(0,2) == _code ) {
                    loadLocale(l);
                    break;
                }
            }
        }
    }
}(window.utils.inParams.lang);

/*
(function embedLocale(lang) {
    var lobj = window[lang];
    if (!!lang && lang.length && !!lobj) {
        var elem, res, s;
        for (var prop in lobj) {
            s = lobj[prop];            
            res = /([^\:]+)\:?(\w+)?$/.exec(prop);
            if (res) {
                elem = $(res[1]);

                if (elem.length) {
                    if (res[2] && res[2].length) {
                        elem.attr(res[2], s);
                    } else {
                        // if (elem.is('button')) 
                            elem.html(s);
                    }
                }
            }
        }
    } 
})(getUrlParams()['lang']);
*/
