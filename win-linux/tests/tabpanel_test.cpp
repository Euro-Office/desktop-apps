/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <memory>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include "components/ctabpanel.h"
#include "cascapplicationmanagerwrapper.h"
#include "OfficeFileFormats.h"
#include "fakesdk.h"

// CTabPanel (src/components/ctabpanel.cpp), the widget around an editor's
// view, against the fake SDK: which views it creates and what it asks them
// to open. Unit test build only (SCOPE unit), as it uses fakesdk.h.

namespace {

class TabPanelTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        FakeSdk::reset();
        m_panel = std::make_unique<CTabPanel>(nullptr, QSize(800, 600));
    }

    std::unique_ptr<CTabPanel> m_panel;
};

} // namespace

TEST_F(TabPanelTest, InitAsEditorCreatesAnEditorView)
{
    m_panel->initAsEditor();

    ASSERT_NE(m_panel->cef(), nullptr);
    EXPECT_EQ(m_panel->cef()->GetType(), cvwtEditor);
    EXPECT_EQ(FakeSdk::view(m_panel->cef()->GetId()), m_panel->cef());
}

TEST_F(TabPanelTest, InitAsSimpleCreatesAPlainView)
{
    m_panel->initAsSimple();

    ASSERT_NE(m_panel->cef(), nullptr);
    EXPECT_EQ(m_panel->cef()->GetType(), cvwtSimple);
}

TEST_F(TabPanelTest, OpensALocalFileOfAKnownFormat)
{
    FakeSdk::setFileFormat(L"/home/me/report.docx", AVS_OFFICESTUDIO_FILE_DOCUMENT_DOCX);
    m_panel->initAsEditor();

    EXPECT_TRUE(m_panel->openLocalFile(L"/home/me/report.docx", L""));
    EXPECT_EQ(FakeSdk::calls("CCefViewEditor::OpenLocalFile"),
              std::vector<std::wstring>{L"/home/me/report.docx"});
}

TEST_F(TabPanelTest, RefusesALocalFileOfUnknownFormat)
{
    m_panel->initAsEditor();

    EXPECT_FALSE(m_panel->openLocalFile(L"/home/me/notes.xyz", L""));
    EXPECT_TRUE(FakeSdk::calls("CCefViewEditor::OpenLocalFile").empty());
}

TEST_F(TabPanelTest, OpensRecentFilesById)
{
    m_panel->initAsEditor();

    EXPECT_TRUE(m_panel->openRecentFile(7));
    EXPECT_EQ(FakeSdk::calls("CCefViewEditor::OpenRecentFile"), std::vector<std::wstring>{L"7"});
}

// New ODF files start from the locale neutral ODF blanks shipped in
// converter/empty/default; without them the SDK uses its OOXML blank.
class TabPanelNewFileTest : public TabPanelTest
{
protected:
    void SetUp() override
    {
        TabPanelTest::SetUp();
        ASSERT_TRUE(m_converter.isValid());
        AscAppManager::getInstance().m_oSettings.file_converter_path = m_converter.path().toStdWString();
        m_panel->initAsEditor();
    }

    std::wstring addBlank(const QString& name)
    {
        QDir(m_converter.path()).mkpath("empty/default");
        const QString path = m_converter.path() + "/empty/default/" + name;
        QFile(path).open(QIODevice::WriteOnly);
        return path.toStdWString();
    }

    QTemporaryDir m_converter;
};

TEST_F(TabPanelNewFileTest, OdfFilesStartFromTheOdfBlank)
{
    const std::wstring odt = addBlank("new.odt"), ods = addBlank("new.ods"), odp = addBlank("new.odp");

    m_panel->createNewFile(AVS_OFFICESTUDIO_FILE_DOCUMENT_ODT, L"Document1.odt");
    m_panel->createNewFile(AVS_OFFICESTUDIO_FILE_SPREADSHEET_ODS, L"Book1.ods");
    m_panel->createNewFile(AVS_OFFICESTUDIO_FILE_PRESENTATION_ODP, L"Presentation1.odp");

    // 255: AscEditorType::etUndefined, the SDK takes the type from the blank
    EXPECT_EQ(FakeSdk::calls("CCefViewEditor::CreateLocalFile"), (std::vector<std::wstring>{
        L"255 Document1.odt " + odt, L"255 Book1.ods " + ods, L"255 Presentation1.odp " + odp}));
}

TEST_F(TabPanelNewFileTest, OdfFilesWithoutBlankUseTheEditorType)
{
    m_panel->createNewFile(AVS_OFFICESTUDIO_FILE_SPREADSHEET_ODS, L"Book1.ods");

    EXPECT_EQ(FakeSdk::calls("CCefViewEditor::CreateLocalFile"), std::vector<std::wstring>{L"2 Book1.ods"});
}

TEST_F(TabPanelNewFileTest, OoxmlFilesNeverUseABlank)
{
    addBlank("new.odt");
    m_panel->createNewFile(AVS_OFFICESTUDIO_FILE_DOCUMENT_DOCX, L"Document1.docx");

    EXPECT_EQ(FakeSdk::calls("CCefViewEditor::CreateLocalFile"), std::vector<std::wstring>{L"0 Document1.docx"});
}
