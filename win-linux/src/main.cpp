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

#ifdef _WIN32
# include "platform_win/singleapplication.h"
#else
# include <gtk/gtk.h>
# include "platform_linux/singleapplication.h"
# include "components/cmessage.h"
# include <unistd.h>
#endif
#include "cascapplicationmanagerwrapper.h"
#include "defines.h"
#include "clangater.h"
#include "clogger.h"
#include "version.h"
#include "utils.h"
#include "chelp.h"
#include "cbrowserauth.h"
#include <QDir>
#include <QStyleFactory>
#include <vector>
#include <QGuiApplication>
#include <QDebug>


int main( int argc, char *argv[] )
{
    bool isWayland = false;
    int new_argc = argc;
    char** new_argv = argv;
    std::vector<char*> dynamic_argv;
#ifdef _WIN32
    Core_SetProcessDpiAwareness();
    Utils::setAppUserModelId();
    WCHAR * cm_line = GetCommandLine();
    InputArgs::init(cm_line);
    if ( InputArgs::contains(L"--assoc") ) {
        return 0;
    }
#else
    dynamic_argv.assign(argv, argv + argc);
    // Decide the platform exactly once. Everything downstream (Qt, GTK, CEF,
    // desktop-sdk) keys off the normalized QT_QPA_PLATFORM / platformName(),
    // never XDG_SESSION_TYPE, so QT_QPA_PLATFORM=xcb stays a working
    // XWayland fallback inside a Wayland session.
    QByteArray platform = qgetenv("QT_QPA_PLATFORM");
    if (platform.isEmpty())
        platform = (qgetenv("XDG_SESSION_TYPE") == "wayland" && !qgetenv("WAYLAND_DISPLAY").isEmpty()) ? "wayland" : "xcb";
    // Qt accepts a fallback list ("wayland;xcb") and variants ("wayland-egl");
    // we need one definite answer.
    platform = platform.split(';').first().trimmed();
    platform = platform.startsWith("wayland") ? "wayland" : "xcb";
    qputenv("QT_QPA_PLATFORM", platform);
    isWayland = (platform == "wayland");

    if (isWayland) {
        qputenv("GDK_BACKEND", "wayland");
        dynamic_argv.push_back(const_cast<char*>("--ozone-platform=wayland"));
    } else {
        qputenv("GDK_BACKEND", "x11");
        // Chromium auto-selects Ozone/Wayland whenever WAYLAND_DISPLAY is
        // set. Inside a Wayland session with QT_QPA_PLATFORM=xcb, CEF would
        // then create its own borderless Wayland window instead of embedding
        // into the Qt X11 window, leaving the editor area black.
        dynamic_argv.push_back(const_cast<char*>("--ozone-platform=x11"));
        if (!qgetenv("WAYLAND_DISPLAY").isEmpty()) {
            // XWayland: with ANGLE's GL backend, closing a browser window can
            // block the GPU process in Mesa's DRI3 swap barrier (XWayland
            // never completes the Present for the already hidden window) and
            // freeze the UI until the GPU watchdog fires (~15-20 s). ANGLE's
            // Vulkan backend avoids that path. Has no effect with GPU disabled.
            dynamic_argv.push_back(const_cast<char*>("--use-angle=vulkan"));
            dynamic_argv.push_back(const_cast<char*>("--enable-features=Vulkan"));
        }
    }
    dynamic_argv.push_back(nullptr);
    new_argc = dynamic_argv.size() - 1;
    new_argv = dynamic_argv.data();

    InputArgs::init(new_argc, new_argv);
    if (geteuid() == 0) {
        CMessage::warning(nullptr, WARNING_LAUNCH_WITH_ADMIN_RIGHTS);
        return 0;
    }
    if ( InputArgs::contains(L"--set-instapp-port") ) {
        Utils::setInstAppPort(std::stoi(InputArgs::argument_value(L"--set-instapp-port")));
        return 0;
    }
#endif
    if (!isWayland) {
        // Plasma and other environments export QT_SCREEN_SCALE_FACTORS /
        // QT_SCALE_FACTOR on X11. In Qt 6 these activate high-DPI scaling
        // even with QT_ENABLE_HIGHDPI_SCALING=0, which breaks this app:
        // widgets become logical-pixel sized while native CEF child windows
        // (SetWindowSize/XConfigureWindow) and _NET_WM_MOVERESIZE coordinates
        // remain in device pixels. The app does its own DPI scaling on X11,
        // so neutralize Qt's completely.
        qunsetenv("QT_SCREEN_SCALE_FACTORS");
        qunsetenv("QT_SCALE_FACTOR");
        qunsetenv("QT_AUTO_SCREEN_SCALE_FACTOR");
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
#else
        QCoreApplication::setAttribute(Qt::AA_DisableHighDpiScaling);
#endif
    } else {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
        // Without this, Qt's Wayland platform plugin disables fractional-
        // scale support and permanently rounds devicePixelRatio() to the
        // nearest integer for ordinary widgets (e.g. a real 1.25 scale
        // reports as 2) -- not a startup race, the default, permanent
        // behavior regardless of how long you wait. Must be set before
        // QGuiApplication is constructed.
        QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
    }
    // On Wayland, skip AA_Use96Dpi to let the compositor's native DPI
    // take effect — otherwise Qt overrides DPI, causing fuzzy text.
    if (!isWayland)
        QCoreApplication::setAttribute(Qt::AA_Use96Dpi);
#ifdef _WIN32
    QCoreApplication::setAttribute(Qt::AA_UseDesktopOpenGL);   // avoid Qt's ANGLE colliding with CEF's libEGL/libGLESv2
#endif

    QCoreApplication::setApplicationName(QString::fromUtf8(WINDOW_NAME));
    QApplication::setApplicationDisplayName(QString::fromUtf8(APP_DISPLAY_NAME));
#ifdef __linux
    QGuiApplication::setDesktopFileName(QString::fromUtf8(DESKTOP_FILE_NAME));
#endif

    QString user_data_path = Utils::getUserPath() + APP_DATA_PATH;
    auto setup_paths = [&user_data_path](CAscApplicationManager * manager) {
#ifdef _WIN32
        QString common_data_path = Utils::getAppCommonPath();
        if ( !common_data_path.isEmpty() ) {
            manager->m_oSettings.SetUserDataPath(common_data_path.toStdWString());
            manager->m_oSettings.user_templates_path = (common_data_path + "/templates").toStdWString();

            Utils::makepath(user_data_path.append("/data"));
            manager->m_oSettings.cookie_path = (user_data_path + "/cookie").toStdWString();
            manager->m_oSettings.recover_path = (user_data_path + "/recover").toStdWString();
            manager->m_oSettings.fonts_cache_info_path = (user_data_path + "/fonts").toStdWString();

            Utils::makepath(QString().fromStdWString(manager->m_oSettings.fonts_cache_info_path));
        } else
#else
#endif
        {
            manager->m_oSettings.SetUserDataPath(user_data_path.toStdWString());
        }
        std::wstring app_path = QDir::toNativeSeparators(QCoreApplication::applicationDirPath()).toStdWString();
        manager->m_oSettings.spell_dictionaries_path    = app_path + L"/dictionaries";
        manager->m_oSettings.file_converter_path        = app_path + L"/converter";
        manager->m_oSettings.recover_path               = (user_data_path + "/recover").toStdWString();
        manager->m_oSettings.user_plugins_path          = (user_data_path + "/sdkjs-plugins").toStdWString();
        manager->m_oSettings.local_editors_path         = app_path + L"/editors/web-apps/apps/api/documents/index.html";
        manager->m_oSettings.system_templates_path      = app_path  + L"/converter/templates";
        manager->m_oSettings.additional_fonts_folder.push_back(app_path + L"/fonts");
        manager->m_oSettings.country = Utils::systemLocationCode().toStdString();
        manager->m_oSettings.connection_error_path      = app_path + L"/editors/webext/noconnect.html";
    };

    if ( InputArgs::contains(L"--version") ) {
        qWarning() << VER_PRODUCTNAME_STR << "ver." << VER_FILEVERSION_STR;
        return 0;
    } else
    if ( InputArgs::contains(L"--help") ) {
        CHelp::out();
        return 0;
    }
    if ( InputArgs::contains(L"--updates-reset") ) {
        GET_REGISTRY_USER(reg_user)
        reg_user.beginGroup("Updates");
        reg_user.remove("");
        reg_user.endGroup();
        reg_user.remove("autoUpdateMode");
    }
    if ( InputArgs::contains(L"--geometry=default") ) {
        GET_REGISTRY_USER(reg_user)
        reg_user.remove("maximized");
        reg_user.remove("position");
    }
    if ( InputArgs::contains(L"--lock-portals") ) {
        GET_REGISTRY_USER(reg_user)
        reg_user.setValue("lockPortals", true);
    } else
    if ( InputArgs::contains(L"--unlock-portals") ) {
        GET_REGISTRY_USER(reg_user)
        reg_user.remove("lockPortals");
    }

    SingleApplication app(new_argc, new_argv);

    if ( !app.isPrimary() ) {
        QString _out_args;
        auto _args = InputArgs::arguments();
        if (_args.size() > 0) {
            foreach (auto w_arg, _args) {
                const QString arg = QString::fromStdWString(w_arg);
                if ( arg.startsWith("--new:") )
                    _out_args.append(arg).append(";");
                else
                if ( arg.mid(0,2) != "--" )
                    _out_args.append(arg + ";");
            }
        }
        bool res = app.sendMessage(_out_args.toUtf8());
        CLogger::log("The instance is not primary and will be closed. Parameter sending status: " + QString::number(res));
        return 0;
    }

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    app.setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif
    app.setStyle(QStyleFactory::create("Fusion"));

    /* the order is important */
#ifdef __linux
    gtk_disable_setlocale();
    gtk_init(&new_argc, &new_argv);
#endif
    CApplicationCEF::Prepare(new_argc, new_argv);
    CApplicationCEF* application_cef = new CApplicationCEF();
    setup_paths(&AscAppManager::getInstance());
    application_cef->Init_CEF(&AscAppManager::getInstance(), new_argc, new_argv);
    /* ********************** */

//    GET_REGISTRY_SYSTEM(reg_system)
    GET_REGISTRY_USER(reg_user)
    reg_user.setFallbacksEnabled(false);

    /* read lang fom different places
     * cmd argument --lang:en apply the language one time
     * cmd argument --keeplang:en also keep the language for next sessions
    */
    CLangater::init();
    CBrowserAuth::instance().restore();

    AscAppManager::initializeApp();
    AscAppManager::startApp();
    AscAppManager::getInstance().StartSpellChecker();
    AscAppManager::getInstance().StartKeyboardChecker();
    AscAppManager::getInstance().CheckFonts();

    bool bIsOwnMessageLoop = false;
    int exit_code = application_cef->RunMessageLoop(bIsOwnMessageLoop);
    if (!bIsOwnMessageLoop)
        exit_code = app.exec();

    AscAppManager::getInstance().CloseApplication();
    delete application_cef;
    return exit_code;
}
