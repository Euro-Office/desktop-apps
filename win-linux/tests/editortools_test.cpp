/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <memory>
#include <QApplication>
#include <QFile>
#include <QFileDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTimer>
#include "ceditortools.h"
#include "components/ctabpanel.h"
#include "fakesdk.h"

// CEditorTools::createEditorPanel (src/ceditortools.cpp): the URL it keeps in
// the new panel's tab data. The fake SDK's external scheme is "euro-office".
// Unit test build only (SCOPE unit), as it uses fakesdk.h.

namespace {

std::unique_ptr<CTabPanel> createPanel(const std::wstring& url)
{
    FakeSdk::reset();
    return std::unique_ptr<CTabPanel>(CEditorTools::createEditorPanel(COpenOptions{url}));
}

} // namespace

TEST(EditorToolsCreatePanel, KeepsAPortalUrl)
{
    auto panel = createPanel(L"https://cloud.example.com/doc");

    ASSERT_NE(panel, nullptr);
    EXPECT_EQ(panel->data()->url(), L"https://cloud.example.com/doc");
}

TEST(EditorToolsCreatePanel, DropsAnOpenSchemeUrl)
{
    auto panel = createPanel(L"euro-office://open|https://cloud.example.com/doc");

    ASSERT_NE(panel, nullptr);
    EXPECT_EQ(FakeSdk::calls("CCefView::load"),
              std::vector<std::wstring>{L"euro-office://open|https://cloud.example.com/doc"});
    EXPECT_TRUE(panel->data()->url().empty());
}

// CEditorTools::processLocalFileSaveAs: the question about a document that
// another app changed (DesktopEditors#425)
namespace {

const std::wstring c_changedFile = L"/tmp/a & b.docx";

// Shows the question, answers it by clicking `button` or, if empty, with
// Escape, and returns what the app replied to the SDK ("<file type> <path>").
std::vector<std::wstring> answerChangedFile(const QString& button, const std::wstring& path = c_changedFile)
{
    FakeSdk::reset();

    auto* data = new NSEditorApi::CAscLocalSaveFileDialog();
    data->put_Path(path);
    data->put_FileType(65);
    data->put_IsFileChanged(true);
    NSEditorApi::CAscCefMenuEvent event(ASC_MENU_EVENT_TYPE_CEF_LOCALFILE_SAVE);
    event.m_pData = data;

    QTimer::singleShot(0, [button] {
        QWidget* dialog = QApplication::activeModalWidget();
        if (!dialog) {
            ADD_FAILURE() << "no dialog";
            return;
        }

        QStringList texts;
        for (auto* label : dialog->findChildren<QLabel*>())
            texts << label->text();
        EXPECT_TRUE(texts.join('\n').contains("a &amp; b.docx")) << texts.join('\n').toStdString();

        QStringList buttons;
        for (auto* item : dialog->findChildren<QPushButton*>()) {
            buttons << item->text();
            EXPECT_EQ(item->isDefault(), item->text() == "Save a copy") << item->text().toStdString();
        }
        EXPECT_EQ(buttons, (QStringList{"Save a copy", "Overwrite", "Cancel"}));

        for (auto* item : dialog->findChildren<QPushButton*>()) {
            if (item->text() == button)
                return item->click();
        }
        QKeyEvent escape(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
        QApplication::sendEvent(dialog, &escape);
    });
    CEditorTools::processLocalFileSaveAs(&event);

    return FakeSdk::calls("CAscApplicationManager::Apply:save");
}

} // namespace

TEST(EditorToolsChangedFile, OverwriteRepliesWithTheSamePathAndFormat)
{
    EXPECT_EQ(answerChangedFile("Overwrite"), std::vector<std::wstring>{L"65 " + c_changedFile});
}

TEST(EditorToolsChangedFile, CancelRepliesWithNoPath)
{
    EXPECT_EQ(answerChangedFile("Cancel"), std::vector<std::wstring>{L"0 "});
}

TEST(EditorToolsChangedFile, EscapeAfterAnEarlierOverwriteCancels)
{
    answerChangedFile("Overwrite");
    EXPECT_EQ(answerChangedFile(""), std::vector<std::wstring>{L"0 "});
}

TEST(EditorToolsChangedFile, SaveACopySuggestsAFreeName)
{
    QTemporaryDir dir;
    const QString path = dir.filePath("a & b.docx");
    ASSERT_TRUE(QFile(path).open(QIODevice::WriteOnly));

    // Notes the name in the file dialog that follows the question, and closes it.
    // The file dialog opens inside the call below, so check for it until it's there
    QString suggested;
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&suggested] {
        if (auto* dialog = qobject_cast<QFileDialog*>(QApplication::activeModalWidget())) {
            suggested = dialog->directory().filePath(dialog->findChild<QLineEdit*>("fileNameEdit")->text());
            dialog->reject();
        }
    });
    timer.start(10);

    EXPECT_EQ(answerChangedFile("Save a copy", path.toStdWString()), std::vector<std::wstring>{L"0 "});
    EXPECT_EQ(suggested, dir.filePath("a & b (1)"));
}
