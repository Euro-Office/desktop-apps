// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

//
//  ASCWindowMode.h
//
//  Window mode (Settings > "Open file in" > window): the start window has no
//  tab bar and turns into the first document opened from it.
//

#import <Cocoa/Cocoa.h>

@interface ASCWindowMode : NSObject
// Portals still open as tabs, so the tab bar is only hidden while there are none. Full screen keeps it
+ (BOOL)shouldHideTabBarInWindowMode:(BOOL)windowMode tabCount:(NSUInteger)tabCount fullScreen:(BOOL)fullScreen;
// A document opened from the start window takes its place when the start window is on screen
+ (BOOL)canReplaceStartWindow:(NSWindow *)startWindow tabCount:(NSUInteger)tabCount;
// The start window comes back when the last document window closes, unless the app is quitting
+ (BOOL)shouldShowStartWindow:(NSWindow *)startWindow
          afterClosingEditor:(NSWindow *)closing
               editorWindows:(NSArray<NSWindow *> *)editorWindows
                 terminating:(BOOL)terminating;
@end
