/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include "crecoveryprompt.h"
#include "cascapplicationmanagerwrapper.h"
#include "cfilechecker.h"
#include <QFileInfo>
#include <QObject>

namespace
{
    CRecoveryPrompt::AskFunction & askFunction()
    {
        static CRecoveryPrompt::AskFunction ask = [](QWidget* parent, const QString& msg, MsgType type, MsgBtns btns) {
            return CMessage::showMessage(parent, msg, type, btns);
        };
        return ask;
    }

    int ask(QWidget* parent, const QString& msg, MsgType type, MsgBtns btns)
    {
        return askFunction()(parent, msg, type, btns);
    }
}

namespace CRecoveryPrompt
{
    void setAskFunction(AskFunction function)
    {
        askFunction() = std::move(function);
    }

    bool resolve(COpenOptions& opts, QWidget* parent)
    {
        if (opts.srctype != etLocalFile && opts.srctype != etRecentFile) {
            return true;
        }

        QString path = !opts.url.isEmpty() ? opts.url : QString::fromStdWString(opts.wurl);
        if (path.isEmpty() || !CFileInspector::isLocalFile(path)) {
            return true;
        }

        QFileInfo info(path);
        if (!info.isFile()) {
            return true;
        }

        const std::wstring wpath = info.absoluteFilePath().toStdWString();
        CAscRecoverMatch match = AscAppManager::getInstance().FindRecoverByPath(wpath);
        if (match.Id < 0) {
            return true;
        }

        // The dialogs show the first line in bold and the rest as plain text, so what the
        // user must not miss goes into the first line.
        const QString name = info.fileName().toHtmlEscaped();
        QString msg;
        if (match.ChangedOnDisk) {
            msg = QObject::tr("%1 has unsaved changes, and the file has been changed since").arg(name) + "<br>" +
                  QObject::tr("The document wasn't closed properly last time. Afterwards the file was changed, "
                              "possibly in another program.") + "<br><br>" +
                  QObject::tr("Recover: saving replaces the newer file.") + "<br>" +
                  QObject::tr("Recover as copy: keeps both.");
        } else {
            msg = QObject::tr("%1 has unsaved changes").arg(name) + "<br>" +
                  QObject::tr("The document wasn't closed properly last time. Do you want to recover your unsaved changes?");
        }
        if (match.Count > 1) {
            msg += "<br><br>" + QObject::tr("Older unsaved versions of this document will be deleted.");
        }

        const MsgBtns buttons = match.ChangedOnDisk ? MsgBtns::mbRecoverDefCopyDiscardCancel
                                                    : MsgBtns::mbDefRecoverCopyDiscardCancel;
        for (;;) {
            int result = ask(parent, msg, MsgType::MSG_WARN, buttons);

            if (result == MODAL_RESULT_RECOVER || result == MODAL_RESULT_RECOVERCOPY) {
                // Ids change as older entries are removed: use the one returned.
                int id = AscAppManager::getInstance().DiscardRecoversByPath(wpath, true);
                if (id < 0) {
                    return true;  // gone meanwhile: just open the file
                }

                bool attach = result == MODAL_RESULT_RECOVER;
                opts.srctype = etRecoveryFile;
                opts.id = id;
                opts.recover_attach = attach;
                if (attach) {
                    // The SDK saves to this path: absolute, but as the user gave it (symlinks kept)
                    opts.wurl = wpath;
                    opts.url = info.absoluteFilePath();
                } else {
                    // A new document: not to be taken for the file's own tab
                    opts.wurl = match.Path;
                    opts.url = QString::fromStdWString(match.Path);
                }
                return true;
            }

            if (result == MODAL_RESULT_DISCARD) {
                QString confirm = QObject::tr("Delete the unsaved changes?") + "<br>" +
                                  QObject::tr("The unsaved changes to %1 will be permanently deleted.").arg(name);
                if (ask(parent, confirm, MsgType::MSG_WARN, MsgBtns::mbYesNo) != MODAL_RESULT_YES) {
                    continue;  // back to the choice
                }

                AscAppManager::getInstance().DiscardRecoversByPath(wpath, false);
                return true;
            }

            return false;  // Cancel, or the dialog was closed
        }
    }

    bool opensOriginal(const COpenOptions& opts)
    {
        if (opts.srctype != etRecoveryFile || !opts.recover_attach || opts.wurl.empty()) {
            return false;
        }

        // Opened from the "Recover files" list, the url is the copy in the recovery folder.
        QString recover = QFileInfo(QString::fromStdWString(AscAppManager::getInstance().m_oSettings.recover_path)).absoluteFilePath();
        QString path = QFileInfo(QString::fromStdWString(opts.wurl)).absoluteFilePath();
        return !recover.isEmpty() && !path.startsWith(recover + "/");
    }
}
