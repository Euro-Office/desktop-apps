/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include "winsparkle.h"

FakeWinSparkle::State &FakeWinSparkle::state()
{
    static State s;
    return s;
}

void FakeWinSparkle::reset()
{
    state() = State();
}

void win_sparkle_init() { ++FakeWinSparkle::state().inits; }
void win_sparkle_cleanup() { ++FakeWinSparkle::state().cleanups; }
void win_sparkle_check_update_with_ui() { ++FakeWinSparkle::state().checksWithUi; }

void win_sparkle_set_appcast_url(const char *url)
{
    FakeWinSparkle::state().appcastUrl = url;
}

int win_sparkle_set_eddsa_public_key(const char *pubkey)
{
    FakeWinSparkle::state().publicKey = pubkey;
    return FakeWinSparkle::state().keyValid ? 1 : 0;
}

void win_sparkle_set_app_build_version(const wchar_t *build)
{
    FakeWinSparkle::state().buildVersion = build;
}

void win_sparkle_set_can_shutdown_callback(win_sparkle_can_shutdown_callback_t callback)
{
    FakeWinSparkle::state().canShutdown = callback;
}

void win_sparkle_set_shutdown_request_callback(win_sparkle_shutdown_request_callback_t callback)
{
    FakeWinSparkle::state().shutdownRequest = callback;
}
