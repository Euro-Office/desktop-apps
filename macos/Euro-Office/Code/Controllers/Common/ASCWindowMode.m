// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

//
//  ASCWindowMode.m
//

#import "ASCWindowMode.h"

@implementation ASCWindowMode

+ (BOOL)shouldHideTabBarInWindowMode:(BOOL)windowMode tabCount:(NSUInteger)tabCount fullScreen:(BOOL)fullScreen {
    return windowMode && tabCount == 0 && !fullScreen;
}

+ (BOOL)canReplaceStartWindow:(NSWindow *)startWindow tabCount:(NSUInteger)tabCount {
    BOOL fullScreen = (startWindow.styleMask & NSWindowStyleMaskFullScreen) != 0;
    return startWindow.isVisible && !startWindow.isMiniaturized && !fullScreen && tabCount == 0;
}

+ (BOOL)shouldShowStartWindow:(NSWindow *)startWindow
          afterClosingEditor:(NSWindow *)closing
               editorWindows:(NSArray<NSWindow *> *)editorWindows
                 terminating:(BOOL)terminating {
    if (!startWindow || startWindow.isVisible || terminating) {
        return NO;
    }
    for (NSWindow *window in editorWindows) {
        if (window != closing && window.isVisible) {
            return NO;
        }
    }
    return YES;
}

@end
