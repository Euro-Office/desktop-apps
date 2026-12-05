/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <QCoreApplication>
#include "cwinsparkle.h"
#include "winsparkle.h"

// src/cwinsparkle.cpp, the Windows in-app updater, against the fake
// WinSparkle in fake-winsparkle/: what it hands WinSparkle and that it never
// starts without a valid EdDSA key. Built with a test feed URL, key and
// version (see CMakeLists.txt). Unit test build only (SCOPE unit).
//
// cwinsparkle.cpp remembers whether WinSparkle was started, so the tests
// depend on running in the order below: refused key first, then a good one.

TEST(WinSparkle, DoesNothingBeforeInit)
{
    FakeWinSparkle::reset();

    WinSparkle::checkWithUi();
    WinSparkle::cleanup();

    EXPECT_EQ(FakeWinSparkle::state().checksWithUi, 0);
    EXPECT_EQ(FakeWinSparkle::state().cleanups, 0);
}

TEST(WinSparkle, DoesNotStartWithAnInvalidKey)
{
    FakeWinSparkle::reset();
    FakeWinSparkle::state().keyValid = false;

    WinSparkle::init();
    WinSparkle::checkWithUi();
    WinSparkle::cleanup();

    EXPECT_EQ(FakeWinSparkle::state().publicKey, "test-public-key");
    EXPECT_EQ(FakeWinSparkle::state().inits, 0);
    EXPECT_EQ(FakeWinSparkle::state().checksWithUi, 0);
    EXPECT_EQ(FakeWinSparkle::state().cleanups, 0);
    EXPECT_EQ(FakeWinSparkle::state().shutdownRequest, nullptr);
}

TEST(WinSparkle, StartsWithTheBuildTimeSettings)
{
    FakeWinSparkle::reset();

    WinSparkle::init();

    const auto &s = FakeWinSparkle::state();
    EXPECT_EQ(s.appcastUrl, "https://updates.example.test/appcast.xml");
    EXPECT_EQ(s.publicKey, "test-public-key");
    EXPECT_EQ(s.buildVersion, L"9.3.8rc.1");
    EXPECT_EQ(s.inits, 1);
    ASSERT_NE(s.canShutdown, nullptr);
    EXPECT_EQ(s.canShutdown(), 1);
    EXPECT_NE(s.shutdownRequest, nullptr);
}

TEST(WinSparkle, ChecksAndCleansUpOnceStarted)
{
    WinSparkle::checkWithUi();
    WinSparkle::cleanup();

    EXPECT_EQ(FakeWinSparkle::state().checksWithUi, 1);
    EXPECT_EQ(FakeWinSparkle::state().cleanups, 1);
}

TEST(WinSparkle, ShutdownRequestClosesWindowsOnTheQtThread)
{
    ASSERT_NE(FakeWinSparkle::state().shutdownRequest, nullptr);

    // Queued, as WinSparkle calls it from its own thread; with no windows
    // open, closing them is a no-op
    FakeWinSparkle::state().shutdownRequest();
    QCoreApplication::processEvents();
}
