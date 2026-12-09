/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QFile>
#include <QTemporaryDir>
#include "cascapplicationmanagerwrapper.h"
#include "utils.h"
#include "OfficeFileFormats.h"
#include "fakesdk.h"

// startApp() with --force-use-window and a file to open. A separate binary
// from startapp_test.cpp, as InputArgs is global and init() appends. Unit
// test build only (SCOPE unit), as it uses fakesdk.h.

TEST(StartApp, ForceUseWindowWithFileOpensOnlyThatFile)
{
    AscAppManager::getInstance();
    FakeSdk::reset();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());
    const QString path = dir.filePath("report.docx");
    ASSERT_TRUE(QFile(path).open(QIODevice::WriteOnly));
    FakeSdk::setFileFormat(path.toStdWString(), AVS_OFFICESTUDIO_FILE_DOCUMENT_DOCX);

    QByteArray file = path.toUtf8();
    char app[] = "app", window[] = "--force-use-window";
    char* argv[] = {app, window, file.data()};
    InputArgs::init(3, argv);
    AscAppManager::startApp();
    QCoreApplication::processEvents();

    EXPECT_EQ(FakeSdk::calls("CCefViewEditor::OpenLocalFile"), std::vector<std::wstring>{path.toStdWString()});
    EXPECT_TRUE(FakeSdk::calls("CCefViewEditor::CreateLocalFile").empty());
}
