/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#ifndef CRECOVERYPROMPT_H
#define CRECOVERYPROMPT_H

#include <functional>
#include <QString>
#include "components/asctabwidget.h"
#include "components/cmessage.h"

class QWidget;

// Opening a local file for which an editor that didn't close cleanly left
// recovery data (unsaved changes): asks the user what to do with it.
//
//   Recover          - opens the recovered document as the original file
//   Recover as copy  - opens it as a new, unsaved document (the file stays as it is)
//   Don't recover    - deletes the recovery data (after a confirmation), opens the file
//   Cancel           - opens nothing, keeps the recovery data
//
// Every choice but Cancel uses up the recovery data: recovering hands it over to
// the new editor, older entries for the same file are deleted.
namespace CRecoveryPrompt
{
    // Checks opts (etLocalFile, or a local etRecentFile) and, if there is
    // recovery data for the file, asks and rewrites opts into an etRecoveryFile
    // open when the user recovers. Returns false if the user cancelled.
    bool resolve(COpenOptions& opts, QWidget* parent);

    // Whether opts is a recovery open that resolve() pointed at the original
    // file: its tab is then that local file's tab.
    bool opensOriginal(const COpenOptions& opts);

    // Shows a message and returns its MODAL_RESULT_*; CMessage::showMessage by
    // default. For tests.
    using AskFunction = std::function<int(QWidget*, const QString&, MsgType, MsgBtns)>;
    void setAskFunction(AskFunction ask);
}

#endif // CRECOVERYPROMPT_H
