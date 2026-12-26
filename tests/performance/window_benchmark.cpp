#include <graphics.h>

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

#if defined(__linux__)
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#endif

#if defined(__APPLE__)
namespace window_benchmark {
bool hasMacDesktop();
bool macWindowFits(int width, int height, std::string& reason);
int inspectMacWindow(void* handle, int width, int height,
    std::string& scale, std::string& pixels, std::string& reason);
}
#endif

namespace {

struct WindowGuard {
    ~WindowGuard() { ege::closegraph(); }
};

#if defined(__linux__)
bool insideDesktopWorkArea(Display* display, ::Window root, int x, int y, int width, int height)
{
    Atom type = None;
    int format = 0;
    unsigned long count = 0, remaining = 0;
    unsigned char* data = nullptr;
    unsigned long desktop = 0;
    const Atom current = XInternAtom(display, "_NET_CURRENT_DESKTOP", True);
    if (current != None && XGetWindowProperty(display, root, current, 0, 1, False,
        XA_CARDINAL, &type, &format, &count, &remaining, &data) == Success
        && type == XA_CARDINAL && format == 32 && count == 1) {
        desktop = *reinterpret_cast<unsigned long*>(data);
    }
    if (data) {
        XFree(data);
    }
    data = nullptr;
    const Atom workArea = XInternAtom(display, "_NET_WORKAREA", True);
    bool inside = true;
    if (workArea != None && desktop <= 65535
        && XGetWindowProperty(display, root, workArea, static_cast<long>(desktop * 4), 4,
            False, XA_CARDINAL, &type, &format, &count, &remaining, &data) == Success
        && type == XA_CARDINAL && format == 32 && count == 4) {
        const auto* bounds = reinterpret_cast<unsigned long*>(data);
        const auto left = static_cast<std::int32_t>(bounds[0]);
        const auto top = static_cast<std::int32_t>(bounds[1]);
        inside = x >= left && y >= top
            && std::int64_t(x) + width <= std::int64_t(left) + std::int64_t(bounds[2])
            && std::int64_t(y) + height <= std::int64_t(top) + std::int64_t(bounds[3]);
    }
    if (data) {
        XFree(data);
    }
    return inside;
}
#endif

bool hasDesktop()
{
    const char* headless = std::getenv("EGE_HEADLESS");
    if (headless && std::string(headless) == "1") {
        return false;
    }
#if defined(__APPLE__)
    return window_benchmark::hasMacDesktop();
#elif defined(__linux__)
    Display* display = XOpenDisplay(nullptr);
    if (!display) {
        return false;
    }
    XCloseDisplay(display);
    return true;
#elif defined(_WIN32)
    HDESK desktop = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!desktop) {
        return false;
    }
    CloseDesktop(desktop);
    return true;
#else
    return false;
#endif
}

int inspectWindow(int width, int height, std::string& scale,
    std::string& pixels, std::string& reason)
{
    const HWND handle = ege::getHWnd();
    if (!handle) {
        reason = "initialization produced no native window";
        return 1;
    }
    if (ege::getwidth() != width || ege::getheight() != height) {
        reason = "canvas dimensions changed: expected=" + std::to_string(width) + "x"
            + std::to_string(height) + " actual=" + std::to_string(ege::getwidth()) + "x"
            + std::to_string(ege::getheight());
        return 1;
    }
#if defined(__APPLE__)
    return window_benchmark::inspectMacWindow(handle, width, height, scale, pixels, reason);
#elif defined(_WIN32)
    RECT client{};
    if (!IsWindow(handle) || !GetClientRect(handle, &client)) {
        reason = "native window query failed";
        return 1;
    }
    if (client.right - client.left != width || client.bottom - client.top != height) {
        reason = "native client dimensions do not match the canvas";
        return 77;
    }
    POINT origin{0, 0}, end{width, height};
    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    if (!ClientToScreen(handle, &origin) || !ClientToScreen(handle, &end)
        || !GetMonitorInfo(MonitorFromWindow(handle, MONITOR_DEFAULTTONEAREST), &monitor)) {
        reason = "monitor geometry query failed";
        return 1;
    }
    if (!IsWindowVisible(handle) || IsIconic(handle)
        || origin.x < monitor.rcWork.left || origin.y < monitor.rcWork.top
        || end.x > monitor.rcWork.right || end.y > monitor.rcWork.bottom) {
        reason = "client area is not fully visible inside one monitor work area";
        return 77;
    }
    using GetDpi = UINT (WINAPI*)(HWND);
    const auto getDpi = reinterpret_cast<GetDpi>(
        reinterpret_cast<void(*)()>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow")));
    const UINT dpi = getDpi ? getDpi(handle) : 0;
    scale = dpi ? std::to_string(dpi / 96.0) : "unmeasured";
    using ToPhysical = BOOL (WINAPI*)(HWND, LPPOINT);
    const auto toPhysical = reinterpret_cast<ToPhysical>(reinterpret_cast<void(*)()>(GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "LogicalToPhysicalPointForPerMonitorDPI")));
    if (toPhysical && toPhysical(handle, &origin) && toPhysical(handle, &end)) {
        pixels = std::to_string(end.x - origin.x) + "x" + std::to_string(end.y - origin.y);
    } else {
        pixels = "unmeasured";
    }
    return 0;
#elif defined(__linux__)
    Display* display = XOpenDisplay(nullptr);
    if (!display) {
        reason = "display connection lost";
        return 1;
    }
    const auto window = static_cast<::Window>(reinterpret_cast<std::uintptr_t>(handle));
    XWindowAttributes attributes{};
    ::Window child = None;
    int x = 0, y = 0;
    const bool queried = XGetWindowAttributes(display, window, &attributes)
        && XTranslateCoordinates(display, window, attributes.root, 0, 0, &x, &y, &child);
    if (!queried) {
        XCloseDisplay(display);
        reason = "native window geometry query failed";
        return 1;
    }
    const bool visible = attributes.map_state == IsViewable
        && attributes.width == width && attributes.height == height && x >= 0 && y >= 0
        && x + width <= WidthOfScreen(attributes.screen)
        && y + height <= HeightOfScreen(attributes.screen)
        && insideDesktopWorkArea(display, attributes.root, x, y, width, height);
    XCloseDisplay(display);
    if (!visible) {
        reason = "client dimensions or visible X11 screen range do not match";
        return 77;
    }
    // shortcut: X11 coordinates do not prove physical output scaling, require desktop evidence.
    scale = "unmeasured";
    pixels = "unmeasured";
    return 0;
#else
    reason = "unsupported native window platform";
    return 77;
#endif
}

} // namespace

int main(int argc, char** argv)
{
    if (argc != 2 || (std::string(argv[1]) != "1080p" && std::string(argv[1]) != "4k")) {
        std::cerr << "usage: ege_window_benchmark 1080p|4k\n";
        return 1;
    }
    if (!hasDesktop()) {
        std::cerr << "unmeasured: no native desktop (or EGE_HEADLESS=1)\n";
        return 77;
    }
    const bool fullHD = std::string(argv[1]) == "1080p";
    const int width = fullHD ? 1920 : 3840;
    const int height = fullHD ? 1080 : 2160;
    std::string scale, pixels, reason;
#if defined(__APPLE__)
    if (!window_benchmark::macWindowFits(width, height, reason)) {
        std::cerr << "unmeasured: " << reason << '\n';
        return 77;
    }
#endif
    ege::initgraph(width, height, ege::INIT_ANIMATION);
    const WindowGuard window;
    if (!ege::is_run() || !ege::getHWnd()) {
        std::cerr << "failed: native window initialization\n";
        return 1;
    }

    int status = 77;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    do {
        // Event processing may also present; it is outside explicit refresh timing.
        ege::delay_ms(0);
        if (!ege::is_run()) {
            std::cerr << "failed: window closed while preparing the scene\n";
            return 1;
        }
        status = inspectWindow(width, height, scale, pixels, reason);
        if (status != 77) {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    } while (std::chrono::steady_clock::now() < deadline);
    if (status != 0) {
        std::cerr << (status == 77 ? "unmeasured: " : "failed: ") << reason << '\n';
        return status;
    }

    ege::setbkcolor(ege::BLACK);
    ege::cleardevice();
    const ege::color_t marker = EGERGB(51, 102, 153);
    ege::putpixel(width - 1, height - 1, marker);
    ege::flushwindow();
    ege::delay_ms(0);
    if (!ege::is_run()) {
        std::cerr << "failed: window closed during the last frame\n";
        return 1;
    }
    status = inspectWindow(width, height, scale, pixels, reason);
    if (status != 0 || (ege::getpixel(width - 1, height - 1) & 0x00ffffffU) != (marker & 0x00ffffffU)) {
        std::cerr << "failed: scene changed after refresh: " << reason << '\n';
        return 1;
    }
    std::cout << "window ready: canvas=" << width << 'x' << height
              << " display_pixels=" << pixels << " scale=" << scale
              << "; physical desktop and display frame rate require observation; no timing record produced\n";
    return 0;
}
