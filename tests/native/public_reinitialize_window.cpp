#include <graphics.h>

#include <chrono>
#include <cstdio>
#include <thread>

#if defined(_WIN32)
#include <windows.h>
#elif defined(__linux__)
#include <X11/Xatom.h>
#include <X11/Xlib.h>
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
void egeTestCloseObservation() { if (observation) XCloseDisplay(observation); }
#endif

namespace
{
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
    if (ege::getHWnd() != first || !waitForWindow(true, false, false))
        return fail("third window did not restore default style/topmost");
    ege::closegraph();
    egeTestCloseObservation();
    std::puts("Public closegraph/re-init contract passed");
    return 0;
}
