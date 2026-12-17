/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <QCoreApplication>
#include "cascapplicationmanagerwrapper.h"
#include "fakesdk.h"
#include "settingssandbox.h"
#include "OfficeFileFormats.h"
#include <QRegularExpression>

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

// The default save format decides the format and name of new files; the
// settings panel can change it unless an administrator enforces one.
class NewFileFormatTest : public AppManagerTest
{
protected:
    void SetUp() override
    {
#ifdef _WIN32
        GTEST_SKIP() << "QSettings::setPath() does not redirect the registry";
#endif
        AppManagerTest::SetUp();
        sandboxSettings();
    }

    static QString userFormat() { return setting(QSettings::UserScope, "DefaultSaveFormat").toString(); }
};

TEST_F(NewFileFormatTest, NewFilesAreOoxmlByDefault)
{
    EXPECT_EQ(AscAppManager::newFileFormat(L"word"), AVS_OFFICESTUDIO_FILE_DOCUMENT_DOCX);
    EXPECT_EQ(AscAppManager::newFileFormat(L"cell"), AVS_OFFICESTUDIO_FILE_SPREADSHEET_XLSX);
    EXPECT_EQ(AscAppManager::newFileFormat(L"slide"), AVS_OFFICESTUDIO_FILE_PRESENTATION_PPTX);
    EXPECT_EQ(AscAppManager::newFileFormat(L"form"), AVS_OFFICESTUDIO_FILE_DOCUMENT_DOCXF);
    EXPECT_EQ(AscAppManager::newFileFormat(L"draw"), AVS_OFFICESTUDIO_FILE_UNKNOWN);
}

TEST_F(NewFileFormatTest, NewFilesFollowTheOdfDefault)
{
    setSetting(QSettings::UserScope, "DefaultSaveFormat", "ODF");

    EXPECT_EQ(AscAppManager::newFileFormat(L"word"), AVS_OFFICESTUDIO_FILE_DOCUMENT_ODT);
    EXPECT_EQ(AscAppManager::newFileFormat(L"cell"), AVS_OFFICESTUDIO_FILE_SPREADSHEET_ODS);
    EXPECT_EQ(AscAppManager::newFileFormat(L"slide"), AVS_OFFICESTUDIO_FILE_PRESENTATION_ODP);
    // forms exist only as OOXML
    EXPECT_EQ(AscAppManager::newFileFormat(L"form"), AVS_OFFICESTUDIO_FILE_DOCUMENT_DOCXF);
}

TEST_F(NewFileFormatTest, NewFileNamesGetTheExtensionOfTheFormat)
{
    // the counters are shared by the whole binary, so only the shape is fixed
    auto matches = [](const QString& name, const QString& pattern) {
        return QRegularExpression("^" + pattern + "$").match(name).hasMatch();
    };
    EXPECT_TRUE(matches(AscAppManager::newFileName(AVS_OFFICESTUDIO_FILE_DOCUMENT_DOCX), "Document\\d+\\.docx"));
    EXPECT_TRUE(matches(AscAppManager::newFileName(AVS_OFFICESTUDIO_FILE_DOCUMENT_ODT), "Document\\d+\\.odt"));
    EXPECT_TRUE(matches(AscAppManager::newFileName(AVS_OFFICESTUDIO_FILE_DOCUMENT_DOCXF), "Document\\d+\\.pdf"));
    EXPECT_TRUE(matches(AscAppManager::newFileName(AVS_OFFICESTUDIO_FILE_SPREADSHEET_XLSX), "Book\\d+\\.xlsx"));
    EXPECT_TRUE(matches(AscAppManager::newFileName(AVS_OFFICESTUDIO_FILE_SPREADSHEET_ODS), "Book\\d+\\.ods"));
    EXPECT_TRUE(matches(AscAppManager::newFileName(AVS_OFFICESTUDIO_FILE_PRESENTATION_PPTX), "Presentation\\d+\\.pptx"));
    EXPECT_TRUE(matches(AscAppManager::newFileName(AVS_OFFICESTUDIO_FILE_PRESENTATION_ODP), "Presentation\\d+\\.odp"));

    setSetting(QSettings::UserScope, "DefaultSaveFormat", "ODF");
    EXPECT_TRUE(matches(AscAppManager::newFileName(L"slide"), "Presentation\\d+\\.odp"));
}

TEST_F(NewFileFormatTest, SettingsPanelStoresTheUserChoice)
{
    applySettings(R"({"defaultsaveformat":"odf"})");
    EXPECT_EQ(userFormat(), "ODF");

    applySettings(R"({"defaultsaveformat":"anything else"})");
    EXPECT_EQ(userFormat(), "OOXML");
}

TEST_F(NewFileFormatTest, SettingsPanelCannotChangeAnEnforcedFormat)
{
    setSetting(QSettings::SystemScope, "DefaultSaveFormat", "ODF");
    setSetting(QSettings::SystemScope, "EnforceDefaultFormat", true);

    applySettings(R"({"defaultsaveformat":"OOXML"})");
    EXPECT_TRUE(userFormat().isEmpty());
    EXPECT_EQ(AscAppManager::newFileFormat(L"word"), AVS_OFFICESTUDIO_FILE_DOCUMENT_ODT);
}
