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

//
//  NSCefView.m
//  CefViewTest
//
//  Created by Oleg Korshul on 14.09.15.
//  Copyright (c) 2015 Ascensio System. All rights reserved.
//

#import "NSCefView.h"
#import "NSString+Extensions.h"
#import "mac_application.h"
#import "mac_cefviewmedia.h"

@interface NSCefView () {
    CCefViewWrapper* m_pCefView;
}
@end


@implementation NSCefView

- (id)initWithFrame:(CGRect)frame
{
    self = [super initWithFrame:frame];
    if (self) {
        CALayer *viewLayer = [CALayer layer];
        
        CGColorRef backColor = CGColorCreateGenericRGB(1.0, 1.0, 1.0, 1.0); //RGB plus Alpha Channel
        [viewLayer setBackgroundColor:backColor];
        CGColorRelease(backColor);
        
        [self setWantsLayer:YES]; // view's backing store is using a Core Animation Layer
        [self setLayer:viewLayer];

        m_pCefView = new CCefViewMedia(self);
    }
    return self;
}

- (void)dealloc {
    [self internalClean];
}

- (CCefView *)cef {
    return m_pCefView ? m_pCefView->GetCefView() : nullptr;
}

- (void)internalClean {
    if (NULL != m_pCefView) {
        if (m_pCefView->GetCefView()) {
            m_pCefView->GetCefView()->OnDestroyWidgetImpl();
        }
        
        delete m_pCefView;
        m_pCefView = NULL;
    }
}

- (void)drawRect:(NSRect)dirtyRect {
    [super drawRect:dirtyRect];
    
    // Drawing code here.
}

- (void)setFrameOrigin:(NSPoint)newOrigin {
    [super setFrameOrigin:newOrigin];
    
    if (m_pCefView) {
        m_pCefView->moveEvent();
    }
}

- (void)setFrameSize:(NSSize)newSize {
    [super setFrameSize:newSize];
    if (m_pCefView) {
        m_pCefView->resizeEvent();
    }
}

- (void)setExternalCloud:(NSString *)provider {
    if (m_pCefView) {
        m_pCefView->GetCefView()->SetExternalCloud([provider stdwstring]);
    }
}

- (void)setBackgroundColor:(NSColor *)color {
    CGFloat red, green, blue, alpha;
    [color getRed:&red green:&green blue:&blue alpha:&alpha];
    
    CGColorRef backColor = CGColorCreateGenericRGB(red, green, blue, 1.0); //RGB plus Alpha Channel
    [self.layer setBackgroundColor:backColor];
    CGColorRelease(backColor);
    
    if (m_pCefView) {
        return m_pCefView->SetBackgroundCefColor(255 * red, 255 * green, 255 * blue);
    }
}

- (NSInteger)uuid {
    if (m_pCefView) {
        return m_pCefView->GetCefView()->GetId();
    }
    
    return NSNotFound;
}

- (void)create:(CAscApplicationManager *)manager withType:(CefViewWrapperType)type {
    switch (type) {
        case cvwtSimple: {
            m_pCefView->m_pCefView = manager->CreateCefView(m_pCefView);
            break;
        }
        case cvwtEditor: {
            m_pCefView->m_pCefView = manager->CreateCefEditor(m_pCefView);
            break;
        }
        default:
            break;
    }
}

- (void)createReporter:(CAscApplicationManager *)manager data:(void *)pData {    
    if (m_pCefView && manager) {
        m_pCefView->m_pCefView = manager->CreateCefPresentationReporter(m_pCefView, (CAscReporterData *)pData);
    }
}

- (void)apply:(NSEditorApi::CAscMenuEvent *)event {
    if (m_pCefView) {
        m_pCefView->GetCefView()->Apply(event);
    }
}

- (void)loadWithUrl:(NSString *)url {
    if (m_pCefView) {
        m_pCefView->GetCefView()->load([url stdwstring]);
    }
}

- (void)createFileWithName:(NSString *)name type:(AscEditorType)type {
    if (m_pCefView) {
        CCefViewEditor * editorView = dynamic_cast<CCefViewEditor *>(m_pCefView->GetCefView());
        
        if (editorView) {
            editorView->CreateLocalFile((AscEditorType)type, [name stdwstring]);
        }
    }
}

- (void)createFileWithNameFromTemplate:(NSString *)name tplpath:(NSString *)path {
    if (m_pCefView) {
        CCefViewEditor * editorView = dynamic_cast<CCefViewEditor *>(m_pCefView->GetCefView());

        if (editorView) {
            editorView->CreateLocalFile(AscEditorType::etUndefined, [name stdwstring], [path stdwstring]);
        }
    }
}

- (void)openFileWithName:(NSString *)name type:(NSInteger)type {
    if (m_pCefView) {
        CCefViewEditor * editorView = dynamic_cast<CCefViewEditor *>(m_pCefView->GetCefView());
        
        if (editorView) {
            editorView->OpenLocalFile([name stdwstring], (int)type);
        }
    }
}

- (void)openRecentFileWithId:(NSInteger)index {
    if (m_pCefView) {
        CCefViewEditor * editorView = dynamic_cast<CCefViewEditor *>(m_pCefView->GetCefView());
        
        if (editorView) {
            editorView->OpenRecentFile((int)index);
        }
    }
}

- (void)openRecoverFileWithId:(NSInteger)index attach:(BOOL)attach openedPath:(NSString *)openedPath {
    if (m_pCefView) {
        CCefViewEditor * editorView = dynamic_cast<CCefViewEditor *>(m_pCefView->GetCefView());

        if (editorView) {
            std::wstring path = [openedPath isKindOfClass:[NSString class]] ? [openedPath stdwstring] : std::wstring();
            editorView->OpenRecoverFile((int)index, attach, path);
        }
    }
}

- (void)focus {
    if (m_pCefView) {
        CCefViewEditor * editorView = dynamic_cast<CCefViewEditor *>(m_pCefView->GetCefView());
        
        if (editorView) {
            editorView->focus();
        }
    }
}

- (void)reload {
    if (m_pCefView) {
        CCefViewEditor * editorView = dynamic_cast<CCefViewEditor *>(m_pCefView->GetCefView());
        
        if (editorView) {
            editorView->reload();
        }
    }
}

- (BOOL)checkCloudCryptoNeedBuild {
    if (m_pCefView && m_pCefView->GetCefView()) {
        if (m_pCefView->GetCefView()->GetType() == cvwtEditor) {
            return ((CCefViewEditor *)m_pCefView->GetCefView())->CheckCloudCryptoNeedBuild();
        }
    }
    return NO;
}

- (BOOL)checkBuilding {
    if (m_pCefView && m_pCefView->GetCefView()) {
        if (m_pCefView->GetCefView()->GetType() == cvwtEditor) {
            return ((CCefViewEditor *)m_pCefView->GetCefView())->IsBuilding();
        }
    }
    return NO;
}

- (BOOL)isSaveLocked {
    if (m_pCefView && m_pCefView->GetCefView()) {
        if (m_pCefView->GetCefView()->GetType() == cvwtEditor) {
            return ((CCefViewEditor *)m_pCefView->GetCefView())->IsSaveLocked();
        }
    }
    return NO;
}

- (NSString *)originalUrl {
    if (m_pCefView && m_pCefView->GetCefView()) {
        return [NSString stringWithstdwstring:m_pCefView->GetCefView()->GetOriginalUrl()];
    }
    return nil;
}

- (void)setParentWidgetInfoWithJson:(NSString *)jsonString {
    CCefView * cef = [self cef];
    if (cef) {
        cef->SetParentWidgetInfo([jsonString stdwstring]);
    }
}

- (void)sendCommand:(NSString *)command withParam:(NSString *)param {
    CCefView * cef = [self cef];
    if (cef) {
        NSEditorApi::CAscExecCommandJS * pCommand = new NSEditorApi::CAscExecCommandJS;
        pCommand->put_Command([command stdwstring]);
        pCommand->put_Param([param stdwstring]);
        
        NSEditorApi::CAscMenuEvent * pEvent = new NSEditorApi::CAscMenuEvent(ASC_MENU_EVENT_TYPE_CEF_EXECUTE_COMMAND_JS);
        pEvent->m_pData = pCommand;
        if (cef->GetType() == cvwtEditor ) {
            pCommand->put_FrameName(L"frameEditor");
        }
        cef->Apply(pEvent);
    }
}

@end
