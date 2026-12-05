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

#ifndef CMAINWINDOW_H
#define CMAINWINDOW_H


#ifdef _WIN32
# include "windows/platform_win/cwindowplatform.h"
#else
# include "windows/platform_linux/cwindowplatform.h"
#endif
#include "cscalingwrapper.h"
#include "components/asctabwidget.h"
#include "components/cdownloadwidget.h"
#include "components/csvgpushbutton.h"
#include <QSettings>
#include <math.h>


class CMainWindow : public CWindowPlatform, public CScalingWrapper
{
    Q_OBJECT
public:
    explicit CMainWindow(const QRect&);
    virtual ~CMainWindow();

    QWidget * editor(int index);
    QRect windowRect() const;
    QString documentName(int vid);
    void selectView(int id);
    void selectView(const QString& url);
    int attachEditor(QWidget *, int index = -1);
    int attachEditor(QWidget *, const QPoint&);
    int editorsCount();
    int editorsCount(const std::wstring& portal);
    bool canPinTabAtPoint(const QPoint& pt);
    bool holdView(int id) const;
    bool slideshowHoldView(int id) const;
    bool isSlideshowMode() const;
    virtual void applyTheme(const std::wstring&) final;
    virtual void focus() final;
    void close();
    bool isAboutToClose() const;
    void cancelClose();
    QSize contentSize();

Q_SIGNALS:
    void aboutToClose();

private:
//    void captureMouse(int);
#ifdef __linux__
    virtual void dragEnterEvent(QDragEnterEvent *event) final;
    virtual void dropEvent(QDropEvent *event) final;
#endif


/** MainPanel **/

public:
    CAscTabWidget * tabWidget();
    void goStart();
    void doOpenLocalFiles(const std::vector<std::wstring> *);
    void doOpenLocalFiles(const QStringList&);
    void createLocalFile(const QString& name, int format);
    void attachStartPanel(QCefView * const);
    void toggleButtonMain(bool, bool delay = false);
    bool holdUid(int) const;
    bool holdUrl(const QString&, AscEditorType) const;
    bool slideshowHoldUrl(const QString&, AscEditorType) const;
    int  startPanelId();
    int  tabCloseRequest(int index = -1);
#ifdef __linux
    void setMouseTracking(bool);
#endif
    void doOpenLocalFile(COpenOptions&);
    void handleWindowAction(const std::wstring& action);
    virtual void setScreenScalingFactor(double, bool resize = true) final;
    virtual void updateScalingFactor(double) final;

protected:
    virtual QString getSaveMessage() const;
    virtual void refreshAboutVersion() {};
    virtual void onLayoutDirectionChanged() final;
#ifdef _WIN32
    virtual void applyWindowState() final;
#endif
    void closeEvent(QCloseEvent *) override;
    void showEvent(QShowEvent *) override;

public Q_SLOTS:
    void pushButtonMainClicked();
    void onTabClicked(int);
    void onTabChanged(int);
    void onTabCloseRequest(int);
    void onEditorActionRequest(int, const QString&);
    void onTabsCountChanged(int, int, int);
    void onWebAppsFeatures(int id, std::wstring);
    void onDocumentType(int id, int type);
    void onDocumentName(void *);
    void onEditorConfig(int, std::wstring cfg);
    void onDocumentChanged(int id, bool changed);
    void onDocumentSave(int id, bool cancel = false);
    void onDocumentSaveInnerRequest(int id);
    void onDocumentDownload(void * info);
    void onDocumentLoadFinished(int);
    void onDocumentFragmented(int, bool);
    void onDocumentFragmentedBuild(int, int);
    void onFullScreen(int id, bool apply);
    void onKeyDown(void *);
    void onLocalFilesOpen(void *);
    void onLocalFileRecent(void *);
    void onLocalFileRecent(const COpenOptions&);
    void onLocalFileLocation(QString);
    void onFileLocation(int, QString);
    void onPortalOpen(QString);
    void onPortalLogout(std::wstring portal);
    void onPortalLogin(int viewid, const std::wstring& json);
    void onPortalUITheme(int viewid, const std::wstring& json);
    void onPortalNew(QString);
    void onPortalCreate();
    void onOutsideAuth(QString);
    void onEditorAllowedClose(int);
    void onWebTitleChanged(int, std::wstring json) {}
    void onDocumentPrint(void *);
    void onReporterMode(int, bool);
    void onErrorPage(int, const std::wstring&);
    virtual void onDocumentReady(int);

private:
    QWidget * createMainPanel(QWidget *parent);
    int  trySaveDocument(int);
    void setTabMenu(int index, const QPoint &pos);

    CAscTabWidget *  m_pTabs = nullptr;
    CSVGPushButton*  m_pButtonMain = nullptr;
    QWidget*         m_pMainWidget = nullptr;
    QPushButton*     m_pButtonProfile = nullptr;
    CDownloadWidget* m_pWidgetDownload = nullptr;
    QString          m_savePortal;
    bool             m_isMaximized = false;
    int              m_saveAction = 0;

    bool m_isCloseAll = false;
    bool m_isStartPageReady = false;
    std::wstring m_keepedAction;

private Q_SLOTS:
    virtual void onCloseEvent() final;
};

#endif // CMAINWINDOW_H
