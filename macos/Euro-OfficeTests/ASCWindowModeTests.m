// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

//
//  ASCWindowModeTests.m
//
//  In window mode the start window hides its tab bar, a document opened from
//  it takes its place, and it comes back after the last document window.
//  ASCWindowMode is looked up at runtime: the hosted test bundle links no app code.
//

#import <XCTest/XCTest.h>
#import "../Euro-Office/Code/Controllers/Common/ASCWindowMode.h"

@interface ASCWindowModeTestWindow : NSWindow
@property (nonatomic) BOOL testMiniaturized;
@property (nonatomic) BOOL testFullScreen;
@end

@implementation ASCWindowModeTestWindow
- (BOOL)isMiniaturized {
    return self.testMiniaturized;
}
- (NSWindowStyleMask)styleMask {
    NSWindowStyleMask mask = [super styleMask];
    return self.testFullScreen ? (mask | NSWindowStyleMaskFullScreen) : mask;
}
@end

@interface ASCWindowModeTests : XCTestCase
@property (nonatomic) Class mode;
@end

@implementation ASCWindowModeTests

- (void)setUp {
    self.mode = NSClassFromString(@"ASCWindowMode");
    XCTAssertNotNil(self.mode, @"ASCWindowMode not found");
}

- (ASCWindowModeTestWindow *)window {
    return [[ASCWindowModeTestWindow alloc] initWithContentRect:NSMakeRect(0, 0, 400, 300)
                                                      styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskMiniaturizable
                                                        backing:NSBackingStoreBuffered
                                                          defer:NO];
}

- (void)testTabBarIsHiddenOnlyInWindowModeWithoutTabs {
    XCTAssertTrue([self.mode shouldHideTabBarInWindowMode:YES tabCount:0 fullScreen:NO]);
    XCTAssertFalse([self.mode shouldHideTabBarInWindowMode:YES tabCount:1 fullScreen:NO], @"a portal tab needs the tab bar");
    XCTAssertFalse([self.mode shouldHideTabBarInWindowMode:NO tabCount:0 fullScreen:NO]);
    XCTAssertFalse([self.mode shouldHideTabBarInWindowMode:YES tabCount:0 fullScreen:YES], @"full screen keeps the tab bar");
}

- (void)testDocumentReplacesOnlyAVisibleStartWindowWithoutTabs {
    ASCWindowModeTestWindow *start = [self window];
    XCTAssertFalse([self.mode canReplaceStartWindow:start tabCount:0], @"hidden start window");

    [start orderFront:nil];
    XCTAssertTrue([self.mode canReplaceStartWindow:start tabCount:0]);
    XCTAssertFalse([self.mode canReplaceStartWindow:start tabCount:1], @"start window with a portal tab");
    XCTAssertFalse([self.mode canReplaceStartWindow:nil tabCount:0]);

    start.testMiniaturized = YES;
    XCTAssertFalse([self.mode canReplaceStartWindow:start tabCount:0], @"minimized start window");
    start.testMiniaturized = NO;
    start.testFullScreen = YES;
    XCTAssertFalse([self.mode canReplaceStartWindow:start tabCount:0], @"full screen start window");
    [start orderOut:nil];
}

- (void)testStartWindowComesBackAfterTheLastDocumentWindow {
    NSWindow *start = [self window];
    NSWindow *closing = [self window];
    NSWindow *other = [self window];
    NSArray *onlyClosing = @[closing];
    NSArray *both = @[closing, other];
    [closing orderFront:nil];

    XCTAssertTrue([self.mode shouldShowStartWindow:start afterClosingEditor:closing
                                     editorWindows:onlyClosing terminating:NO]);
    XCTAssertFalse([self.mode shouldShowStartWindow:start afterClosingEditor:closing
                                      editorWindows:onlyClosing terminating:YES], @"app is quitting");
    XCTAssertTrue([self.mode shouldShowStartWindow:start afterClosingEditor:closing
                                     editorWindows:both terminating:NO], @"other window is hidden");

    [other orderFront:nil];
    XCTAssertFalse([self.mode shouldShowStartWindow:start afterClosingEditor:closing
                                      editorWindows:both terminating:NO], @"another document is open");

    [start orderFront:nil];
    XCTAssertFalse([self.mode shouldShowStartWindow:start afterClosingEditor:closing
                                      editorWindows:onlyClosing terminating:NO], @"start window already shown");
    [start orderOut:nil];
    [closing orderOut:nil];
    [other orderOut:nil];
}

// File > New Window: the app delegate validates every menu item it is the target of
- (void)testNewWindowMenuItemIsEnabled {
    id delegate = NSApp.delegate;
    SEL action = NSSelectorFromString(@"onMenuNewWindow:");
    if (![delegate respondsToSelector:action]) {
        XCTSkip(@"needs the app as test host");
    }
    NSMenuItem *item = [[NSMenuItem alloc] initWithTitle:@"New Window" action:action keyEquivalent:@"n"];
    XCTAssertTrue([delegate validateMenuItem:item]);
}

@end
