#include <graphics.h>
#include "record.h"

#import <AppKit/AppKit.h>
#import <CoreGraphics/CoreGraphics.h>

#include <cmath>
#include <string>

namespace window_benchmark {

bool hasMacDesktop()
{
    CFDictionaryRef session = CGSessionCopyCurrentDictionary();
    if (!session) {
        return false;
    }
    CFRelease(session);
    return true;
}

bool macWindowFits(int width, int height, std::string& reason)
{
    @autoreleasepool {
        std::string available;
        for (NSScreen* screen in NSScreen.screens) {
            const NSSize size = screen.visibleFrame.size;
            if (size.width >= width && size.height >= height) {
                return true;
            }
            if (!available.empty()) {
                available += "; ";
            }
            available += std::to_string(std::llround(size.width)) + "x"
                + std::to_string(std::llround(size.height));
        }
        reason = "target=" + std::to_string(width) + "x" + std::to_string(height)
            + " logical points exceeds available screen work areas="
            + (available.empty() ? "none" : available);
        return false;
    }
}

int inspectMacWindow(void* handle, int width, int height,
    perf::Display& display, std::string& reason)
{
    @autoreleasepool {
        NSWindow* window = (__bridge NSWindow*)handle;
        NSView* view = window.contentView;
        NSScreen* screen = window.screen;
        if (!window || !view || !screen) {
            reason = "native window, content view or screen unavailable";
            return 1;
        }
        const NSRect content = [view convertRect:view.bounds toView:nil];
        const NSRect onScreen = [window convertRectToScreen:content];
        if (!window.visible || window.miniaturized
            || !(window.occlusionState & NSWindowOcclusionStateVisible)
            || view.bounds.size.width != width || view.bounds.size.height != height
            || !NSContainsRect(screen.visibleFrame, onScreen)) {
            reason = "client area is not fully visible inside one screen work area";
            return 77;
        }
        const NSRect backing = [view convertRectToBacking:view.bounds];
        display.scale = std::to_string(window.backingScaleFactor);
        display.pixels = std::to_string(std::llround(backing.size.width)) + "x"
            + std::to_string(std::llround(backing.size.height));
        if (@available(macOS 12.0, *)) {
            const double minimum = screen.minimumRefreshInterval;
            const double maximum = screen.maximumRefreshInterval;
            if (std::isfinite(minimum) && minimum > 0 && minimum == maximum) {
                display.refreshHz = std::to_string(1.0 / minimum);
            }
        }
        display.mode += ";screen=" + std::to_string([screen.deviceDescription[@"NSScreenNumber"] unsignedIntValue])
            + ";origin=" + std::to_string(onScreen.origin.x) + ":" + std::to_string(onScreen.origin.y);
        return 0;
    }
}

} // namespace window_benchmark
