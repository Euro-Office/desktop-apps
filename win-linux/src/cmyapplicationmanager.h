/*
 * Copyright (C) Ascensio System SIA, 2009-2026
 *
 * This program is a free software product. You can redistribute it and/or
 * modify it under the terms of the GNU Affero General Public License (AGPL)
 * version 3 as published by the Free Software Foundation, together with the
 * additional terms provided in the LICENSE file.
 *
 * This program is distributed WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. For
 * details, see the GNU AGPL at: https://www.gnu.org/licenses/agpl-3.0.html
 *
 * You can contact Ascensio System SIA by email at info@onlyoffice.com
 * or by postal mail at 20A-6 Ernesta Birznieka-Upisha Street, Riga,
 * LV-1050, Latvia, European Union.
 *
 * The interactive user interfaces in modified versions of the Program
 * are required to display Appropriate Legal Notices in accordance with
 * Section 5 of the GNU AGPL version 3.
 *
 * No trademark rights are granted under this License.
 *
 * All non-code elements of the Product, including illustrations,
 * icon sets, and technical writing content, are licensed under the
 * Creative Commons Attribution-ShareAlike 4.0 International License:
 * https://creativecommons.org/licenses/by-sa/4.0/legalcode
 *
 * This license applies only to such non-code elements and does not
 * modify or replace the licensing terms applicable to the Program's
 * source code, which remains licensed under the GNU Affero General
 * Public License v3.
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 */

/*
 * SPDX-FileCopyrightText: Euro-Office contributors
 * Modified by Euro-Office contributors, see MODIFICATIONS.txt
 */

#ifndef QASCAPPLICATIONMANAGER
#define QASCAPPLICATIONMANAGER

#include "../../lib/include/cefapplication.h"
#include "../../lib/include/applicationmanager.h"

#include <QFileDialog>
#include "qmainpanel.h"

class CMyApplicationManager : public CAscApplicationManager
{
private:
    QMainPanel * m_pPanel;

public:
    CMyApplicationManager()
    {
        m_pPanel = NULL;
        qRegisterMetaType<std::wstring>("std::wstring");
    }

public:
    void setMainPanel(QMainPanel * panel)
    {
        m_pPanel = panel;
    }

    virtual void StartSaveDialog(const std::wstring& sName)
    {
        // Route this through QMainPanel so we can use Qt signals/slots.
        // Making QAscApplicationManager inherit QObject would expose the slots through
        // CAscApplicationManager, but the library should stay independent of Qt.

//        ((QMainPanel*)m_pPanel)->sendDialogSave(sName);
        QMetaObject::invokeMethod(m_pPanel, "onDialogSave", Qt::QueuedConnection, Q_ARG(std::wstring, sName));
    }
};

#endif // QASCAPPLICATIONMANAGER

