// SPDX-FileCopyrightText: 2026 Euro-Office contributors
// SPDX-License-Identifier: AGPL-3.0-only

//
//  ASCDetachedTabTests.m
//
//  A tab dragged out of the main window opens in an editor window with the
//  main window's normal (not zoomed) size, and can't be pinned back until
//  that window drag ends.
//

#import <XCTest/XCTest.h>
#import <objc/runtime.h>

@interface ASCDetachedTabTests : XCTestCase
@end

@implementation ASCDetachedTabTests

- (NSWindowController *)mainWindowController {
    Class titleWindowClass = NSClassFromString(@"ASCTitleWindow");
    for (NSWindow *window in [NSApp windows]) {
        if ([window isKindOfClass:titleWindowClass]) {
            return window.windowController;
        }
    }
    return nil;
}

- (void)testNormalFrameIsTheFrameBeforeZoom {
    NSWindowController *controller = [self mainWindowController];
    XCTAssertNotNil(controller, @"main window not found in test host");
    NSWindow *window = controller.window;
    NSRect original = window.frame;

    [window setFrame:NSMakeRect(100, 100, 900, 600) display:NO];
    NSRect normal = window.frame;
    XCTAssertTrue([(id)controller windowShouldZoom:window toFrame:NSMakeRect(0, 0, 1000, 700)]);
    [window setFrame:NSMakeRect(0, 0, 1000, 700) display:NO];
    NSRect zoomed = window.frame;
    XCTAssertFalse(NSEqualRects(normal, zoomed));

    // Pretend the window is zoomed now.
    Method method = class_getInstanceMethod([window class], @selector(isZoomed));
    IMP originalIsZoomed = method_setImplementation(method, imp_implementationWithBlock(^BOOL(id me) {
        return YES;
    }));
    NSRect zoomedNormal;
    @try {
        zoomedNormal = [[(id)controller valueForKey:@"normalFrame"] rectValue];
    } @finally {
        method_setImplementation(method, originalIsZoomed);
    }

    NSRect unzoomedNormal = [[(id)controller valueForKey:@"normalFrame"] rectValue];
    [window setFrame:original display:NO];

    XCTAssertTrue(NSEqualRects(zoomedNormal, normal), @"zoomed window: normalFrame %@, expected %@",
                  NSStringFromRect(zoomedNormal), NSStringFromRect(normal));
    XCTAssertTrue(NSEqualRects(unzoomedNormal, zoomed), @"unzoomed window: normalFrame must be the current frame");
}

- (void)testDetachedTabCanBePinnedOnlyAfterTheDragEnds {
    NSWindowController *controller = [self mainWindowController];
    XCTAssertNotNil(controller, @"main window not found in test host");
    id titlebar = [controller valueForKey:@"titlebarController"];
    id tabsControl = [titlebar valueForKey:@"tabsControl"];
    NSRect frame = controller.window.frame;
    NSPoint inTitleBar = NSMakePoint(NSMidX(frame), NSMaxY(frame) - 2);
    NSPoint outside = NSMakePoint(NSMinX(frame) - 100, NSMinY(frame) - 100);
    SEL canPin = NSSelectorFromString(@"canPinTabAtPoint:");
    BOOL (*canPinAt)(id, SEL, NSPoint) = (BOOL (*)(id, SEL, NSPoint))[titlebar methodForSelector:canPin];

    XCTAssertTrue(canPinAt(titlebar, canPin, inTitleBar));

    // Right after a detach the window is still over the title bar.
    [tabsControl setValue:@NO forKey:@"tabPinAllowed"];
    XCTAssertFalse(canPinAt(titlebar, canPin, inTitleBar), @"pinned the tab that was just detached");

    // Leaving the title bar allows pinning again.
    XCTAssertFalse(canPinAt(titlebar, canPin, outside));
    XCTAssertTrue(canPinAt(titlebar, canPin, inTitleBar));

    // So does the end of the editor window drag.
    [tabsControl setValue:@NO forKey:@"tabPinAllowed"];
    [[NSNotificationCenter defaultCenter] postNotificationName:@"UI_editorWindowEndMoving" object:nil];
    XCTAssertTrue([[tabsControl valueForKey:@"tabPinAllowed"] boolValue]);
    XCTAssertTrue(canPinAt(titlebar, canPin, inTitleBar));
}

@end
