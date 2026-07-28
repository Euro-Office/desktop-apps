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

#ifndef DEFINES_H
#define DEFINES_H

#define rePortalName        "^https?:\\/\\/(.+)"
#define reFileExtension     "\\.(\\w{1,10})$"
#define reUserName          "([^\\.]+)\\.?([^\\.]+)?"
#define reCmdLang           "--(keep)?lang[:|=](\\w{2,5})"

#define APP_NAME "DesktopEditors"
#define APP_TITLE "Euro-Office"
#ifdef __linux
# define APP_DATA_PATH "/euro-office/desktopeditors"
# define REG_GROUP_KEY "euro-office"
# define APP_MUTEX_NAME "asc:editors"
# ifndef DESKTOP_FILE_NAME
#  define DESKTOP_FILE_NAME "euro-office-desktopeditors"
# endif
#else
# define APP_DATA_PATH "/Euro-Office/DesktopEditors"
# define APP_REG_NAME  "Euro-Office"
# define REG_GROUP_KEY "Euro-Office"
# define REG_UNINST_KEY "Euro-Office Desktop Editors"
# define APP_MUTEX_NAME "EuroOffice-DesktopEditors"
#endif

#define WINDOW_NAME "Euro-Office"
#define WINDOW_TITLE WINDOW_NAME
// The name users see in window titles, the taskbar, message boxes and
// notifications. WINDOW_NAME stays fixed: it is also the application name,
// which settings and data paths depend on.
#ifdef ABOUT_PAGE_APP_NAME
# define APP_DISPLAY_NAME ABOUT_PAGE_APP_NAME
#else
# define APP_DISPLAY_NAME APP_TITLE
#endif
#define WINDOW_CLASS_NAME L"EuroOfficeEditorsWindowClass"
#define WINDOW_EDITOR_CLASS_NAME L"SingleWindowClass"
#define REG_APP_NAME "DesktopEditors"
#define APP_DEFAULT_LOCALE "en-US"
#define APP_DEFAULT_SYSTEM_LOCALE 1
#define APP_USER_MODEL_ID "EuroOffice.Documents.5"
#define APP_SIMPLE_WINDOW_TITLE "Euro-Office Editor"
#define APP_PROTOCOL "oo-office"
#define FILE_PREFIX "eurooffice_"

/* default format new documents are saved in. resolved from the registry
 * cascade (system scope, then user scope) by Utils::defaultSaveFormat() */
#define SAVE_FORMAT_OOXML "OOXML"
#define SAVE_FORMAT_ODF   "ODF"
#define APP_DEFAULT_SAVE_FORMAT SAVE_FORMAT_OOXML

#define URL_SITE                "https://github.com/Euro-Office"
#define URL_SIGNUP              "https://onlyoffice.com/registration.aspx?desktop=true"

#define GET_REGISTRY_USER(variable) \
    QSettings variable(QSettings::NativeFormat, QSettings::UserScope, REG_GROUP_KEY, REG_APP_NAME);
#define GET_REGISTRY_SYSTEM(variable) \
    QSettings variable(QSettings::SystemScope, REG_GROUP_KEY, REG_APP_NAME);

#define LOCAL_PATH_OPEN         1
#define LOCAL_PATH_SAVE         2

#define ACTIONPANEL_CONNECT     255
#define ACTIONPANEL_ACTIVATE    ACTIONPANEL_CONNECT + 1

#define URL_AGPL "https://www.gnu.org/licenses/agpl-3.0.en.html"
#define DOWNLOAD_PAGE "https://www.onlyoffice.com/en/download-desktop.aspx"
#define RELEASE_NOTES "https://github.com/ONLYOFFICE/DesktopEditors/blob/master/CHANGELOG.md"

#ifdef __linux
typedef unsigned char BYTE;
#else
# define UM_INSTALL_UPDATE      WM_USER+254
#endif

#define UM_ENDMOVE (QEvent::User + 2)

#define TO_WSTR(str)            L ## str
#define WSTR(str)               TO_WSTR(str)

#ifdef __linux
# define VK_F1 0x70
# define VK_F4 0x73
# define VK_TAB 0x09
#endif

#define APP_PORT   12010
#define SVC_PORT   12011
#define INSTANCE_SVC_PORT 12012
// ONLYOFFICE uses 13012, so a different port lets both run side by side on Linux
#define INSTANCE_APP_PORT 13013

#define WARNING_LAUNCH_WITH_ADMIN_RIGHTS "App can't working correctly under admin rights."

#include "defines_p.h"

#endif // DEFINES_H

