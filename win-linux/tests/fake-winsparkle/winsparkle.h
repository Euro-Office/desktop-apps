/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#ifndef FAKE_WINSPARKLE_H
#define FAKE_WINSPARKLE_H

// Stands in for WinSparkle's winsparkle.h in the unit test build, so
// src/cwinsparkle.cpp compiles on Linux. Declares only what the app uses;
// the definitions in winsparkle.cpp record the calls (see FakeWinSparkle).

#include <string>

#ifndef _WIN32
# define __cdecl
#endif

extern "C" {
typedef int (__cdecl *win_sparkle_can_shutdown_callback_t)();
typedef void (__cdecl *win_sparkle_shutdown_request_callback_t)();

void __cdecl win_sparkle_init();
void __cdecl win_sparkle_cleanup();
void __cdecl win_sparkle_set_appcast_url(const char *url);
int __cdecl win_sparkle_set_eddsa_public_key(const char *pubkey);
void __cdecl win_sparkle_set_app_build_version(const wchar_t *build);
void __cdecl win_sparkle_set_can_shutdown_callback(win_sparkle_can_shutdown_callback_t callback);
void __cdecl win_sparkle_set_shutdown_request_callback(win_sparkle_shutdown_request_callback_t callback);
void __cdecl win_sparkle_check_update_with_ui();
}

namespace FakeWinSparkle
{
    struct State {
        std::string appcastUrl;
        std::string publicKey;
        std::wstring buildVersion;
        bool keyValid = true;   // what win_sparkle_set_eddsa_public_key returns
        int inits = 0;
        int cleanups = 0;
        int checksWithUi = 0;
        win_sparkle_can_shutdown_callback_t canShutdown = nullptr;
        win_sparkle_shutdown_request_callback_t shutdownRequest = nullptr;
    };

    State &state();
    void reset();
}

#endif // FAKE_WINSPARKLE_H
