/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include <gtest/gtest.h>
#include <QFile>
#include <QTemporaryDir>
#include <deque>
#include <vector>
#include "crecoveryprompt.h"
#include "cascapplicationmanagerwrapper.h"
#include "fakesdk.h"

// CRecoveryPrompt (src/crecoveryprompt.cpp): opening a local file that has
// unsaved changes left by a crash, against the fake SDK. The dialogs are
// replaced by scripted answers. Unit test build only (SCOPE unit).

namespace {

struct Asked
{
    QString msg;
    MsgBtns buttons;
};

class RecoveryPromptTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        FakeSdk::reset();
        ASSERT_TRUE(m_dir.isValid());

        m_file = m_dir.filePath("report.docx");
        QFile f(m_file);
        ASSERT_TRUE(f.open(QIODevice::WriteOnly));
        f.write("content");
        f.close();

        AscAppManager::getInstance().m_oSettings.recover_path = m_dir.filePath("recover").toStdWString();

        CRecoveryPrompt::setAskFunction([this](QWidget*, const QString& msg, MsgType, MsgBtns buttons) {
            m_asked.push_back({msg, buttons});
            if (m_answers.empty()) {
                return int(MODAL_RESULT_CANCEL);
            }
            int answer = m_answers.front();
            m_answers.pop_front();
            return answer;
        });
    }

    void TearDown() override
    {
        CRecoveryPrompt::setAskFunction(nullptr);
    }

    void setRecover(int id, bool changed = false, int count = 1)
    {
        CAscRecoverMatch match;
        match.Id = id;
        match.Path = m_dir.filePath("recover/DE_1/report.docx").toStdWString();
        match.Count = count;
        match.ChangedOnDisk = changed;
        FakeSdk::setRecover(m_file.toStdWString(), match);
    }

    COpenOptions localOpts() const
    {
        COpenOptions opts{m_file.toStdWString(), etLocalFile};
        opts.url = m_file;
        return opts;
    }

    QTemporaryDir m_dir;
    QString m_file;
    std::deque<int> m_answers;
    std::vector<Asked> m_asked;
};

} // namespace

TEST_F(RecoveryPromptTest, FileWithoutRecoveryDataOpensAsUsual)
{
    COpenOptions opts = localOpts();

    EXPECT_TRUE(CRecoveryPrompt::resolve(opts, nullptr));
    EXPECT_EQ(opts.srctype, etLocalFile);
    EXPECT_TRUE(m_asked.empty());
    EXPECT_EQ(FakeSdk::calls("CAscApplicationManager::FindRecoverByPath"),
              std::vector<std::wstring>{m_file.toStdWString()});
}

TEST_F(RecoveryPromptTest, OnlyLocalFilesAreChecked)
{
    COpenOptions missing{m_dir.filePath("missing.docx").toStdWString(), etLocalFile};
    COpenOptions remote{std::wstring(L"https://cloud.example/doc.docx"), etRecentFile};
    COpenOptions recovery{m_file.toStdWString(), etRecoveryFile, 3};
    setRecover(7);

    EXPECT_TRUE(CRecoveryPrompt::resolve(missing, nullptr));
    EXPECT_TRUE(CRecoveryPrompt::resolve(remote, nullptr));
    EXPECT_TRUE(CRecoveryPrompt::resolve(recovery, nullptr));
    EXPECT_TRUE(m_asked.empty());
    EXPECT_TRUE(FakeSdk::calls("CAscApplicationManager::FindRecoverByPath").empty());
}

TEST_F(RecoveryPromptTest, RecoverOpensTheChangesAsTheOriginalFile)
{
    setRecover(7);
    m_answers = {MODAL_RESULT_RECOVER};
    COpenOptions opts = localOpts();

    EXPECT_TRUE(CRecoveryPrompt::resolve(opts, nullptr));

    ASSERT_EQ(m_asked.size(), 1u);
    EXPECT_EQ(m_asked[0].buttons, MsgBtns::mbDefRecoverCopyDiscardCancel);
    EXPECT_TRUE(m_asked[0].msg.contains("report.docx"));
    EXPECT_EQ(opts.srctype, etRecoveryFile);
    EXPECT_EQ(opts.id, 7);
    EXPECT_TRUE(opts.recover_attach);
    EXPECT_EQ(opts.url, m_file);
    EXPECT_EQ(FakeSdk::calls("CAscApplicationManager::DiscardRecoversByPath"),
              std::vector<std::wstring>{m_file.toStdWString() + L" keep"});
    EXPECT_EQ(opts.wurl, m_file.toStdWString());
    EXPECT_TRUE(CRecoveryPrompt::opensOriginal(opts));
}

TEST_F(RecoveryPromptTest, RecoverAsCopyOpensANewDocument)
{
    setRecover(7);
    m_answers = {MODAL_RESULT_RECOVERCOPY};
    COpenOptions opts = localOpts();

    EXPECT_TRUE(CRecoveryPrompt::resolve(opts, nullptr));

    EXPECT_EQ(opts.srctype, etRecoveryFile);
    EXPECT_EQ(opts.id, 7);
    EXPECT_FALSE(opts.recover_attach);
    EXPECT_EQ(opts.url, m_dir.filePath("recover/DE_1/report.docx"));
    EXPECT_FALSE(CRecoveryPrompt::opensOriginal(opts));
}

TEST_F(RecoveryPromptTest, ChangedFileWarnsAndDefaultsToACopy)
{
    setRecover(7, true);
    COpenOptions opts = localOpts();

    EXPECT_FALSE(CRecoveryPrompt::resolve(opts, nullptr));

    ASSERT_EQ(m_asked.size(), 1u);
    EXPECT_EQ(m_asked[0].buttons, MsgBtns::mbRecoverDefCopyDiscardCancel);
    // The warning is in the first line, the one the dialogs show in bold
    EXPECT_TRUE(m_asked[0].msg.section("<br>", 0, 0).contains("changed since"));
}

TEST_F(RecoveryPromptTest, OlderVersionsAreMentioned)
{
    setRecover(7, false, 3);
    COpenOptions opts = localOpts();

    CRecoveryPrompt::resolve(opts, nullptr);

    ASSERT_EQ(m_asked.size(), 1u);
    EXPECT_TRUE(m_asked[0].msg.contains("Older unsaved versions"));
}

TEST_F(RecoveryPromptTest, DontRecoverDeletesTheChangesAfterConfirmation)
{
    setRecover(7);
    m_answers = {MODAL_RESULT_DISCARD, MODAL_RESULT_YES};
    COpenOptions opts = localOpts();

    EXPECT_TRUE(CRecoveryPrompt::resolve(opts, nullptr));

    ASSERT_EQ(m_asked.size(), 2u);
    EXPECT_EQ(m_asked[1].buttons, MsgBtns::mbYesNo);
    EXPECT_EQ(opts.srctype, etLocalFile);
    EXPECT_EQ(FakeSdk::calls("CAscApplicationManager::DiscardRecoversByPath"),
              std::vector<std::wstring>{m_file.toStdWString() + L" all"});
}

TEST_F(RecoveryPromptTest, DeclinedConfirmationGoesBackToTheChoice)
{
    setRecover(7);
    m_answers = {MODAL_RESULT_DISCARD, MODAL_RESULT_NO, MODAL_RESULT_RECOVER};
    COpenOptions opts = localOpts();

    EXPECT_TRUE(CRecoveryPrompt::resolve(opts, nullptr));

    ASSERT_EQ(m_asked.size(), 3u);
    EXPECT_EQ(m_asked[2].buttons, MsgBtns::mbDefRecoverCopyDiscardCancel);
    EXPECT_EQ(opts.srctype, etRecoveryFile);
    EXPECT_EQ(FakeSdk::calls("CAscApplicationManager::DiscardRecoversByPath"),
              std::vector<std::wstring>{m_file.toStdWString() + L" keep"});
}

TEST_F(RecoveryPromptTest, CancelOpensNothingAndKeepsTheChanges)
{
    setRecover(7);
    m_answers = {MODAL_RESULT_CANCEL};
    COpenOptions opts = localOpts();

    EXPECT_FALSE(CRecoveryPrompt::resolve(opts, nullptr));
    EXPECT_EQ(opts.srctype, etLocalFile);
    EXPECT_TRUE(FakeSdk::calls("CAscApplicationManager::DiscardRecoversByPath").empty());
}

TEST_F(RecoveryPromptTest, LocalRecentFilesAreCheckedToo)
{
    setRecover(7);
    m_answers = {MODAL_RESULT_RECOVER};
    COpenOptions opts{m_file.toStdWString(), etRecentFile, 2};
    opts.url = m_file;

    EXPECT_TRUE(CRecoveryPrompt::resolve(opts, nullptr));
    EXPECT_EQ(opts.srctype, etRecoveryFile);
    EXPECT_EQ(opts.id, 7);
}

TEST_F(RecoveryPromptTest, ListEntriesInTheRecoveryFolderAreNotTheOriginal)
{
    COpenOptions opts{m_dir.filePath("recover/DE_1/report.docx").toStdWString(), etRecoveryFile, 0};

    EXPECT_FALSE(CRecoveryPrompt::opensOriginal(opts));
}
