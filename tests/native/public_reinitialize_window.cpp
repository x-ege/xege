#include <graphics.h>
#include <ege/egecontrolbase.h>

#include <chrono>
#include <cstdio>
#include <thread>
#include <initializer_list>

#if defined(_WIN32)
#include <windows.h>
#elif defined(__linux__)
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <algorithm>
#endif

#if defined(__APPLE__)
extern bool egeTestInitializeObservation();
extern bool egeTestWindowMatches(HWND handle, bool visible, bool borderless, bool topmost);
extern void egeTestCloseObservation();
#elif defined(_WIN32)
bool egeTestInitializeObservation() { return GetDesktopWindow() != nullptr; }
bool egeTestWindowMatches(HWND handle, bool visible, bool borderless, bool topmost)
{
    if (!handle || !IsWindow(handle)) return false;
    const LONG_PTR style = GetWindowLongPtrW(handle, GWL_STYLE);
    const LONG_PTR exstyle = GetWindowLongPtrW(handle, GWL_EXSTYLE);
    return (IsWindowVisible(handle) != FALSE) == visible
        && ((style & WS_CAPTION) == 0) == borderless
        && ((exstyle & WS_EX_TOPMOST) != 0) == topmost;
}
void egeTestCloseObservation() {}
#elif defined(__linux__)
namespace
{
Display* observation = nullptr;
}
bool egeTestInitializeObservation()
{
    // Keep the X server alive throughout the public initgraph() sequence.
    observation = XOpenDisplay(nullptr);
    return observation != nullptr;
}
bool egeTestWindowMatches(HWND handle, bool visible, bool borderless, bool topmost)
{
    if (!handle) return false;
    const ::Window window = static_cast<::Window>(reinterpret_cast<std::uintptr_t>(handle));
    XWindowAttributes attributes{};
    if (!XGetWindowAttributes(observation, window, &attributes)) return false;
    if ((attributes.map_state == IsViewable) != visible) return false;
    const Atom motif = XInternAtom(observation, "_MOTIF_WM_HINTS", False);
    const Atom state = XInternAtom(observation, "_NET_WM_STATE", False);
    const Atom above = XInternAtom(observation, "_NET_WM_STATE_ABOVE", False);
    Atom actualType = None;
    int format = 0;
    unsigned long count = 0, remaining = 0;
    unsigned char* value = nullptr;
    bool actualBorderless = false;
    if (XGetWindowProperty(observation, window, motif, 0, 5, False, motif,
            &actualType, &format, &count, &remaining, &value) == Success
        && actualType == motif && format == 32 && count == 5 && value) {
        const auto* hints = reinterpret_cast<const unsigned long*>(value);
        actualBorderless = (hints[0] & 2) && hints[2] == 0;
    }
    if (value) XFree(value);
    value = nullptr;
    bool actualTopmost = false;
    if (XGetWindowProperty(observation, window, state, 0, 1024, False, XA_ATOM,
            &actualType, &format, &count, &remaining, &value) == Success
        && actualType == XA_ATOM && format == 32 && value) {
        const auto* states = reinterpret_cast<const Atom*>(value);
        actualTopmost = std::find(states, states + count, above) != states + count;
    }
    if (value) XFree(value);
    return actualBorderless == borderless && actualTopmost == topmost;
}
bool egeTestNativeResizeRepaint(HWND handle)
{
    const ::Window window = static_cast<::Window>(reinterpret_cast<std::uintptr_t>(handle));
    ege::setbkcolor(ege::BLACK);
    ege::cleardevice();
    ege::setfillcolor(EGERGB(51, 102, 153));
    ege::bar(4, 4, 24, 24);
    ege::flushwindow();

    // Resize through X11 (as a desktop WM does), not the public resizewindow
    // API. Do not draw again after resizing; the painted pixels must remain.
    XResizeWindow(observation, window, 240, 160);
    XFlush(observation);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    do {
        ege::delay_ms(0);
        if (ege::getwidth() == 240 && ege::getheight() == 160) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    } while (std::chrono::steady_clock::now() < deadline);
    if (ege::getwidth() != 240 || ege::getheight() != 160
        || (ege::getpixel(12, 12) & 0x00FFFFFFu) != (EGERGB(51, 102, 153) & 0x00FFFFFFu)
        || (ege::getpixel(200, 120) & 0x00FFFFFFu) != 0) return false;
    ege::flushwindow();
    // The drawing and observation X connections are independent; a single
    // XGetImage could precede server processing of the drawing request.
    bool presented = false;
    const auto presentDeadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    do {
        XImage* image = XGetImage(observation, window, 12, 12, 1, 1, AllPlanes, ZPixmap);
        if (image) {
            const unsigned long pixel = XGetPixel(image, 0, 0);
            presented = image->red_mask == 0xFF0000 && image->green_mask == 0x00FF00
                && image->blue_mask == 0x0000FF && (pixel & 0xFFFFFFu) == 0x336699u;
            XDestroyImage(image);
        }
        if (presented) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    } while (std::chrono::steady_clock::now() < presentDeadline);
    // Explicit API preserves the existing clearing rule.
    ege::resizewindow(256, 192);
    return presented && (ege::getpixel(12, 12) & 0x00FFFFFFu) == 0;
}
void egeTestCloseObservation() { if (observation) XCloseDisplay(observation); }
#endif

namespace
{
class ReinitializeInUpdate final : public ege::egeControlBase {
public:
    explicit ReinitializeInUpdate(int target) : target(target) {}
    bool finished = false;
    bool reentered = false;
    int depth = 0;
    const int target;

    int onUpdate() override
    {
        if (finished) return 0;
        // Bound the failing case rather than letting the test overflow its
        // stack. The completion flag must only be written after initgraph.
        if (depth++) {
            reentered = true;
            --depth;
            return 0;
        }
        ege::closegraph();
        ege::initgraph(120, 80, target);
        finished = true;
        --depth;
        return 0;
    }
};

bool waitForWindow(bool visible, bool borderless, bool topmost)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    do {
        ege::delay_ms(0);
        if (egeTestWindowMatches(ege::getHWnd(), visible, borderless, topmost)) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    } while (std::chrono::steady_clock::now() < deadline);
    return false;
}
int fail(const char* message)
{
    std::fprintf(stderr, "Public re-init contract failed: %s\n", message);
    ege::closegraph();
    egeTestCloseObservation();
    return 1;
}
}

int main()
{
    if (!egeTestInitializeObservation()) return 77;
    ege::initgraph(96, 64, ege::INIT_DEFAULT | ege::INIT_NOFORCEEXIT);
    auto first = ege::getHWnd();
    if (!first || !waitForWindow(true, false, false)) return fail("first titled window not visible");
#if defined(__linux__)
    if (!egeTestNativeResizeRepaint(first)) return fail("native resize lost canvas/presented pixels or explicit resize did not clear");
#endif
    ege::closegraph();
    if (!waitForWindow(false, false, false)) return fail("closegraph did not hide");

    ege::initgraph(80, 48, ege::INIT_NOBORDER | ege::INIT_TOPMOST
        | ege::INIT_HIDE | ege::INIT_NOFORCEEXIT | ege::INIT_RENDERMANUAL);
    if (ege::getHWnd() != first || !waitForWindow(false, true, true))
        return fail("reusable window did not adopt hidden/borderless/topmost mode");
    ege::showwindow();
    if (!waitForWindow(true, true, true)) return fail("second window did not show styled");
    ege::closegraph();
    ege::initgraph(96, 64, ege::INIT_DEFAULT | ege::INIT_NOFORCEEXIT);
#ifdef _WIN32
    // Do not invoke delay_ms() before observing this marker: doing so would
    // force a redraw and hide a disabled automatic rendering timer.
    ege::putpixel(23, 24, EGERGB(17, 191, 83));
    bool autoPresented = false;
    const auto idleDeadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    do {
        HDC dc = GetDC(first);
        if (dc) {
            autoPresented = GetPixel(dc, 23, 24) == RGB(17, 191, 83);
            ReleaseDC(first, dc);
        }
        if (autoPresented) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    } while (std::chrono::steady_clock::now() < idleDeadline);
    if (!autoPresented) return fail("idle manual-to-auto did not restart rendering");
#endif
    if (ege::getHWnd() != first || !waitForWindow(true, false, false))
        return fail("third window did not restore default style/topmost");
    // Both transitions must complete without re-entering the same update.
    // Win32 additionally needs its independent timer-stop acknowledgement.
    for (int target : {
             ege::INIT_NOFORCEEXIT | ege::INIT_RENDERMANUAL,
             ege::INIT_NOFORCEEXIT | ege::INIT_DEFAULT}) {
        ReinitializeInUpdate control(target);
        ege::delay_ms(100);
        if (!control.finished || control.reentered || ege::getHWnd() != first
            || !egeTestWindowMatches(first, true, false, false)) {
            std::fprintf(stderr, "target=%d finished=%d reentered=%d depth=%d\n",
                target, control.finished, control.reentered, control.depth);
            return fail("control callback reinitialization failed or re-entered");
        }
    }
    ege::closegraph();
    egeTestCloseObservation();
    std::puts("Public closegraph/re-init contract passed");
    // CTest reads this marker through a pipe. Publish it before GUI teardown.
    std::fflush(stdout);
    return 0;
}
