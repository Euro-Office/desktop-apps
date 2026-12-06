/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <QCoreApplication>
#include "cascapplicationmanagerwrapper.h"
#include "fakesdk.h"

// CAscApplicationManagerWrapper (src/cascapplicationmanagerwrapper.cpp)
// against the fake SDK. AscAppManager is a singleton that lives for the whole
// suite. Unit test build only (SCOPE unit), as it uses fakesdk.h.

namespace {

void applySettings(const QString& json)
{
    auto* data = new NSEditorApi::CAscExecCommand;
    data->put_Command(L"settings:apply");
    data->put_Param(json.toStdWString());
    auto* event = new NSEditorApi::CAscCefMenuEvent(ASC_MENU_EVENT_TYPE_CEF_EXECUTE_COMMAND);
    event->m_pData = data;
    FakeSdk::sendEvent(event);

    // the app handles SDK events queued
    QCoreApplication::processEvents();
}

class AppManagerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        AscAppManager::getInstance();
        FakeSdk::reset();
    }
};

} // namespace

// The UI scaling can't change while the app runs; the new value is written
// to the user settings when the app quits.
TEST_F(AppManagerTest, ChangedScalingIsSavedWhenTheAppQuits)
{
    applySettings(R"({"uiscaling":"150"})");
    EXPECT_EQ(AscAppManager::userSettings(L"force-scale"), L"");

    emit AscAppManager::getInstance().aboutToQuit();
    EXPECT_EQ(AscAppManager::userSettings(L"force-scale"), L"1.5");
    EXPECT_EQ(AscAppManager::userSettings(L"system-scale"), L"0");
}

TEST_F(AppManagerTest, SystemScalingIsSavedWhenTheAppQuits)
{
    applySettings(R"({"uiscaling":"0"})");

    emit AscAppManager::getInstance().aboutToQuit();
    EXPECT_EQ(AscAppManager::userSettings(L"force-scale"), L"default");
    EXPECT_EQ(AscAppManager::userSettings(L"system-scale"), L"1");
}
