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


#include "ctabpanel.h"
#include "cascapplicationmanagerwrapper.h"
#include "ceditortools.h"
#include "defines.h"
#include "cefview.h"
#include <QHBoxLayout>
#include <QGuiApplication>
#include "cmessage.h"


using namespace NSEditorApi;

CTabPanel * CTabPanel::createEditorPanel(QWidget *parent, const QSize& s)
{
    QColor c = AscAppManager::themes().current().color(CTheme::ColorRole::ecrWindowBackground);
    CTabPanel * panel = new CTabPanel(parent, s, c);
    panel->initAsEditor();
    return panel;
}

CTabPanel::CTabPanel(QWidget *parent, const QSize& s)
    : CTabPanel(parent, s, QColor(244,244,244))
{
}

CTabPanel::CTabPanel(QWidget *parent, const QSize& s, const QColor& c)
    : QWidget(parent)
    , m_pViewer(AscAppManager::createViewer(this, s))
{
    QHBoxLayout *_layout = new QHBoxLayout(this);
    _layout->setSpacing(0);
    _layout->setContentsMargins(0,0,0,0);
    _layout->addWidget(m_pViewer);
    setLayout(_layout);
    m_pViewer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_pViewer->SetBackgroundCefColor(uchar(c.red()), uchar(c.green()), uchar(c.blue()));

    // The native window is only needed to host CEF's own window (X11/Windows).
    // On Wayland CEF renders off-screen into the GL overlay, and a native child
    // becomes an opaque wl_subsurface that fully covers the toplevel when the
    // window is maximized. Mutter then withholds the toplevel's frame callbacks,
    // so Qt stops repainting and the UI looks frozen.
    if (QGuiApplication::platformName() != QLatin1String("wayland")) {
        setAttribute(Qt::WA_DontCreateNativeAncestors);
        setAttribute(Qt::WA_NativeWindow);
    }
}

CTabPanel::~CTabPanel()
{
    if ( m_pViewer )
        delete m_pViewer, m_pViewer = nullptr;

    if ( m_pLoader )
        delete m_pLoader, m_pLoader = nullptr;

    if ( m_pData )
        delete m_pData, m_pData = nullptr;
}

void CTabPanel::setBackground(const QColor& c)
{
    m_pViewer->SetBackgroundCefColor(uchar(c.red()), uchar(c.green()), uchar(c.blue()));
}

QCefView * CTabPanel::view() const
{
    return m_pViewer;
}

CCefView * CTabPanel::cef() const
{
    return m_pViewer->GetCefView();
}

void CTabPanel::setView(QCefView * v)
{
    if ( m_pViewer )
        delete m_pViewer, m_pViewer = nullptr;

    m_pViewer = v;
}

CAscTabData * CTabPanel::data() const
{
    return m_pData;
}

void CTabPanel::setData(CAscTabData * d)
{
    if ( m_pData )
        delete m_pData, m_pData = nullptr;

    m_pData = d;
}

void CTabPanel::initAsEditor()
{
#ifdef USE_PARTICULAR_LOADER
    GET_REGISTRY_USER(_reg_user);

# if defined(QT_DEBUG)
    QString _loader_path = _reg_user.value("loaderpage").value<QString>();
# endif

    m_pLoader = new QCefView(this);
    //m_pLoader->setGeometry(0,0, width(), height());
    m_pLoader->Create(&AscAppManager::getInstance(), cvwtSimple);
    m_pLoader->GetCefView()->load(_loader_path.toStdWString());

    m_pViewer->hide();
#endif

    m_pViewer->Create(&AscAppManager::getInstance(), cvwtEditor);
}

void CTabPanel::initAsSimple()
{
    m_pViewer->Create(&AscAppManager::getInstance(), cvwtSimple);
}

void CTabPanel::openLocalFile(const std::wstring& path, int format, const std::wstring& params)
{
    static_cast<CCefViewEditor *>(m_pViewer->GetCefView())->OpenLocalFile(path, format, params);
}

bool CTabPanel::openLocalFile(const std::wstring& path, const std::wstring& params)
{
    int _format = CCefViewEditor::GetFileFormat(path);
    if ( _format == 0 )
        return false;

    static_cast<CCefViewEditor *>(m_pViewer->GetCefView())->OpenLocalFile(path, _format, params);
    return true;
}

void CTabPanel::createLocalFile(AscEditorType format, const std::wstring& name)
{
    static_cast<CCefViewEditor *>(m_pViewer->GetCefView())->CreateLocalFile(format, name);
}

void CTabPanel::createLocalFile(const std::wstring& templatepath, const std::wstring& name)
{
    static_cast<CCefViewEditor *>(m_pViewer->GetCefView())->CreateLocalFile(AscEditorType::etUndefined, name, templatepath);
}

void CTabPanel::createLocalFile(int templateid, const std::wstring& name)
{
    static_cast<CCefViewEditor *>(m_pViewer->GetCefView())->CreateLocalFile(AscEditorType::etUndefined, templateid, name);
}

void CTabPanel::createNewFile(int format, const std::wstring& name)
{
    const std::wstring blank = AscAppManager::newFileBlank(format);
    if ( blank.empty() )
        createLocalFile(CEditorTools::editorTypeFromFormat(format), name);
    else createLocalFile(blank, name);
}

bool CTabPanel::openRecoverFile(int id)
{
    return static_cast<CCefViewEditor *>(m_pViewer->GetCefView())->OpenRecoverFile(id);
}

bool CTabPanel::openRecentFile(int id)
{
    return static_cast<CCefViewEditor *>(m_pViewer->GetCefView())->OpenRecentFile(id);
}

bool CTabPanel::isReady()
{
    return m_isReady;
}

bool CTabPanel::hasUncommittedChanges()
{
    if (m_pViewer) {
        CCefViewEditor *pViewEditor = (CCefViewEditor*)m_pViewer->GetCefView();
        return pViewEditor && pViewEditor->IsSaveLocked();
    }
    return false;
}

/*void CTabPanel::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    m_pViewer->resize(event->size());
}*/

/*void CTabPanel::showEvent(QShowEvent *)
{
//    cef()->resizeEvent();
}*/

/*void CTabPanel::paintEvent(QPaintEvent *)
{
    QStyleOption opt;
    opt.init(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
}*/

/*void CTabPanel::timerEvent(QTimerEvent *)
{
     if ( m_startSize == m_lastSize ) {
        cef()->resizeEvent();

        QObject::killTimer(m_idTimerResize);
        m_idTimerResize = 0;
    } else {
        m_startSize = m_lastSize;
    }
}*/

void CTabPanel::closeEvent(QCloseEvent *event)
{
    emit closePanel(event);
}

/*void CTabPanel::resize(int w, int h)
{
    if ( m_idTimerResize == 0 ) {
        m_startSize = QSize(w, h);
        m_idTimerResize = QObject::startTimer(200);
    }

    m_lastSize = QSize(w, h);
}*/

void CTabPanel::applyLoader(const QString& cmd, const QString& args)
{
    if ( m_pLoader ) {
        if ( cmd == "hide" ) {
            m_pViewer->show();
            m_pLoader->hide();
        } else {
            AscAppManager::sendCommandTo(m_pLoader, cmd, args);
        }
    }
}

void CTabPanel::setReady()
{
    m_isReady = true;
}

void CTabPanel::showFullScreen()
{
    QWidget::setWindowTitle(data()->title());
    QWidget::showFullScreen();
    //m_pViewer->setGeometry(QRect(0,0,width(),height()));
}

void CTabPanel::showNormal()
{
    QWidget::showNormal();
}

bool CTabPanel::reporterMode() const
{
    return m_isReporterOn;
}

void CTabPanel::setReporterMode(bool status)
{
    m_isReporterOn = status;
}
