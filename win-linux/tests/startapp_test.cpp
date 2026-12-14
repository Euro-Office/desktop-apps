/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <QCoreApplication>
#include "cascapplicationmanagerwrapper.h"
#include "utils.h"
#include "fakesdk.h"

// CAscApplicationManagerWrapper::startApp() with the command line arguments
// in InputArgs, against the fake SDK. InputArgs is global and init() appends,
// so this binary holds a single startApp() test. Unit test build only
// (SCOPE unit), as it uses fakesdk.h.

TEST(StartApp, ForceUseWindowWithNewOpensOnlyTheRequestedDocument)
{
    AscAppManager::getInstance();
    FakeSdk::reset();

    char app[] = "app", window[] = "--force-use-window", cell[] = "--new:cell";
    char* argv[] = {app, window, cell};
    InputArgs::init(3, argv);
    AscAppManager::startApp();
    QCoreApplication::processEvents();

    const auto created = FakeSdk::calls("CCefViewEditor::CreateLocalFile");
    ASSERT_EQ(created.size(), 1u);
    EXPECT_EQ(created[0], L"2 Book1.xlsx");
}
