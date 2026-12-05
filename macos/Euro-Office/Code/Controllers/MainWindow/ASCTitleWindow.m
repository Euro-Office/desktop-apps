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
//  ASCTitleWindow.m
//  ONLYOFFICE
//
//  Created by Alexander Yuzhin on 9/8/15.
//  Copyright (c) 2015 Ascensio System SIA. All rights reserved.
//

#import "ASCTitleWindow.h"
#import "ASCTitleWindowController.h"
#import "ASCConstants.h"

@interface ASCTitleWindow()
@property (strong) NSTitlebarAccessoryViewController *dummyTitlebarAccessoryViewController;
@end

@implementation ASCTitleWindow

- (instancetype)initWithContentRect:(NSRect)contentRect styleMask:(NSWindowStyleMask)style backing:(NSBackingStoreType)backingStoreType defer:(BOOL)flag {
    self = [super initWithContentRect:contentRect styleMask:style backing:backingStoreType defer:flag];
    
    if (self) {
        [self initialize];
    }
    
    return self;
}

- (instancetype)initWithContentRect:(NSRect)contentRect styleMask:(NSWindowStyleMask)style backing:(NSBackingStoreType)backingStoreType defer:(BOOL)flag screen:(NSScreen *)screen {
    self = [super initWithContentRect:contentRect styleMask:style backing:backingStoreType defer:flag screen:screen];
    
    if (self) {
        [self initialize];
    }
    
    return self;
}

- (NSWindowTitleVisibility)titleVisibility {
    return NSWindowTitleHidden;
}

- (void) setFrame:(NSRect)frameRect display:(BOOL)flag {
    [super setFrame:frameRect display:flag];
    [[NSNotificationCenter defaultCenter] postNotificationName:ASCEventNameMainWindowSetFrame object:self];
}

- (void)setTitleBarHeight:(CGFloat)titleBarHeight {
    if (_dummyTitlebarAccessoryViewController) {
        [self removeTitlebarAccessoryViewControllerAtIndex:0];
    }
       
    NSVisualEffectView * view = [[NSVisualEffectView alloc] initWithFrame:NSMakeRect(0, 0, 10, titleBarHeight)];
    _dummyTitlebarAccessoryViewController = [NSTitlebarAccessoryViewController new];
    _dummyTitlebarAccessoryViewController.view = view;
    _dummyTitlebarAccessoryViewController.fullScreenMinHeight = titleBarHeight;
    [self addTitlebarAccessoryViewController:_dummyTitlebarAccessoryViewController];
}

- (void)initialize {
    if (@available(macOS 11, *)) {
        NSToolbar * customToolbar = [NSToolbar new];
        customToolbar.showsBaselineSeparator = false;
        self.titlebarAppearsTransparent = true;
        self.titleVisibility = NSWindowTitleHidden;
        self.toolbar = customToolbar;
    }
}

- (void) performClose:(id)sender {
    ASCTitleWindowController *windowController = (ASCTitleWindowController *)self.windowController;
    if (!windowController || [windowController shouldPerformClose]) {
        [super performClose:sender];
    }
}

@end
