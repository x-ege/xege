#include <graphics.h>
#import <AppKit/AppKit.h>
#include <cstdlib>

bool egeTestInitializeObservation()
{
    setenv("EGE_MACOS_TEST_NO_ACTIVATE", "1", 1);
    CFDictionaryRef session = CGSessionCopyCurrentDictionary();
    if (!session) return false;
    CFRelease(session);
    return true;
}

bool egeTestWindowMatches(HWND handle, bool visible, bool borderless, bool topmost)
{
    @autoreleasepool {
        NSWindow* window = (__bridge NSWindow*)reinterpret_cast<void*>(handle);
        return window && window.visible == visible
            && ((window.styleMask & NSWindowStyleMaskTitled) == 0) == borderless
            && (window.level == NSFloatingWindowLevel) == topmost;
    }
}
void egeTestCloseObservation() {}
