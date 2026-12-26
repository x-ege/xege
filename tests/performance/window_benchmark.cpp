#include <graphics.h>
#include "record.h"

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

#if defined(__linux__)
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <memory>
#endif

#if defined(__APPLE__)
namespace window_benchmark
{
bool hasMacDesktop();
bool macWindowFits(int width, int height, std::string& reason);
int  inspectMacWindow(void* handle, int width, int height, perf::Display& display, std::string& reason);
} // namespace window_benchmark
#endif

namespace
{

struct WindowGuard
{
    ~WindowGuard() { ege::closegraph(); }
};

#if defined(__linux__)
bool insideDesktopWorkArea(Display* display, ::Window root, int x, int y, int width, int height)
{
    Atom           type   = None;
    int            format = 0;
    unsigned long  count = 0, remaining = 0;
    unsigned char* data    = nullptr;
    unsigned long  desktop = 0;
    const Atom     current = XInternAtom(display, "_NET_CURRENT_DESKTOP", True);
    if (current != None &&
        XGetWindowProperty(
            display, root, current, 0, 1, False, XA_CARDINAL, &type, &format, &count, &remaining, &data) == Success &&
        type == XA_CARDINAL && format == 32 && count == 1)
    {
        desktop = *reinterpret_cast<unsigned long*>(data);
    }
    if (data) {
        XFree(data);
    }
    data                = nullptr;
    const Atom workArea = XInternAtom(display, "_NET_WORKAREA", True);
    bool       inside   = true;
    if (workArea != None && desktop <= 65535 &&
        XGetWindowProperty(display, root, workArea, static_cast<long>(desktop * 4), 4, False, XA_CARDINAL, &type,
            &format, &count, &remaining, &data) == Success &&
        type == XA_CARDINAL && format == 32 && count == 4)
    {
        const auto* bounds = reinterpret_cast<unsigned long*>(data);
        const auto  left   = static_cast<std::int32_t>(bounds[0]);
        const auto  top    = static_cast<std::int32_t>(bounds[1]);
        inside = x >= left && y >= top && std::int64_t(x) + width <= std::int64_t(left) + std::int64_t(bounds[2]) &&
            std::int64_t(y) + height <= std::int64_t(top) + std::int64_t(bounds[3]);
    }
    if (data) {
        XFree(data);
    }
    return inside;
}
#endif

class Desktop
{
public:
    bool available();
    int  inspect(int width, int height, perf::Display& display, std::string& reason) const;

#if defined(__linux__)
private:
    std::unique_ptr<Display, decltype(&XCloseDisplay)> connection{nullptr, XCloseDisplay};
#endif
};

bool Desktop::available()
{
    const char* headless = std::getenv("EGE_HEADLESS");
    if (headless && std::string(headless) == "1") {
        return false;
    }
#if defined(__APPLE__)
    return window_benchmark::hasMacDesktop();
#elif defined(__linux__)
    // Closing the last client can reset X11 between the desktop check and initgraph.
    connection.reset(XOpenDisplay(nullptr));
    return connection != nullptr;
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

int Desktop::inspect(int width, int height, perf::Display& display, std::string& reason) const
{
    display.mode      = "INIT_ANIMATION;event_pump=delay_ms(0);sync=backend-default;display_fps=unmeasured";
    display.refreshHz = "unmeasured";
    const HWND handle = ege::getHWnd();
    if (!handle) {
        reason = "initialization produced no native window";
        return 1;
    }
    if (ege::getwidth() != width || ege::getheight() != height) {
        reason = "canvas dimensions changed: expected=" + std::to_string(width) + "x" + std::to_string(height) +
            " actual=" + std::to_string(ege::getwidth()) + "x" + std::to_string(ege::getheight());
        return 1;
    }
#if defined(__APPLE__)
    return window_benchmark::inspectMacWindow(handle, width, height, display, reason);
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
    POINT          origin{0, 0}, end{width, height};
    MONITORINFOEXW monitor{};
    monitor.cbSize = sizeof(monitor);
    if (!ClientToScreen(handle, &origin) || !ClientToScreen(handle, &end) ||
        !GetMonitorInfoW(MonitorFromWindow(handle, MONITOR_DEFAULTTONEAREST), reinterpret_cast<MONITORINFO*>(&monitor)))
    {
        reason = "monitor geometry query failed";
        return 1;
    }
    if (!IsWindowVisible(handle) || IsIconic(handle) || origin.x < monitor.rcWork.left ||
        origin.y < monitor.rcWork.top || end.x > monitor.rcWork.right || end.y > monitor.rcWork.bottom)
    {
        reason = "client area is not fully visible inside one monitor work area";
        return 77;
    }
    using GetDpi      = UINT(WINAPI*)(HWND);
    const auto getDpi = reinterpret_cast<GetDpi>(
        reinterpret_cast<void (*)()>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow")));
    const UINT dpi = getDpi ? getDpi(handle) : 0;
    display.scale  = dpi ? std::to_string(dpi / 96.0) : "unmeasured";
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (EnumDisplaySettingsW(monitor.szDevice, ENUM_CURRENT_SETTINGS, &mode) && mode.dmDisplayFrequency > 1) {
        display.refreshHz = std::to_string(mode.dmDisplayFrequency);
    }
    display.mode += ";screen=";
    for (const wchar_t* name = monitor.szDevice; *name; ++name) {
        display.mode += static_cast<char>(*name);
    }
    display.mode          += ";origin=" + std::to_string(origin.x) + ":" + std::to_string(origin.y);
    using ToPhysical       = BOOL(WINAPI*)(HWND, LPPOINT);
    const auto toPhysical  = reinterpret_cast<ToPhysical>(reinterpret_cast<void (*)()>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "LogicalToPhysicalPointForPerMonitorDPI")));
    if (toPhysical && toPhysical(handle, &origin) && toPhysical(handle, &end)) {
        display.pixels = std::to_string(end.x - origin.x) + "x" + std::to_string(end.y - origin.y);
    } else {
        display.pixels = "unmeasured";
    }
    return 0;
#elif defined(__linux__)
    const auto        window = static_cast<::Window>(reinterpret_cast<std::uintptr_t>(handle));
    XWindowAttributes attributes{};
    ::Window          child = None;
    int               x = 0, y = 0;
    const bool        queried = XGetWindowAttributes(connection.get(), window, &attributes) &&
        XTranslateCoordinates(connection.get(), window, attributes.root, 0, 0, &x, &y, &child);
    if (!queried) {
        reason = "native window geometry query failed";
        return 1;
    }
    const bool visible = attributes.map_state == IsViewable && attributes.width == width &&
        attributes.height == height && x >= 0 && y >= 0 && x + width <= WidthOfScreen(attributes.screen) &&
        y + height <= HeightOfScreen(attributes.screen) &&
        insideDesktopWorkArea(connection.get(), attributes.root, x, y, width, height);
    const std::string screen = std::to_string(XScreenNumberOfScreen(attributes.screen));
    if (!visible) {
        reason = "client dimensions or visible X11 screen range do not match";
        return 77;
    }
    // shortcut: X11 coordinates do not prove physical output scaling, require desktop evidence.
    display.scale   = "unmeasured";
    display.pixels  = "unmeasured";
    display.mode   += ";screen=" + screen + ";origin=" + std::to_string(x) + ":" + std::to_string(y);
    return 0;
#else
    reason = "unsupported native window platform";
    return 77;
#endif
}

bool drawFrameNumber(int number)
{
    for (int bit = 0; bit < 8; ++bit) {
        const ege::color_t color = (number & (1 << bit)) ? ege::WHITE : ege::BLACK;
        ege::setfillcolor(color);
        ege::bar(16 + bit * 36, 16, 48 + bit * 36, 48);
        if ((ege::getpixel(32 + bit * 36, 32) & 0x00ffffffU) != (color & 0x00ffffffU)) {
            std::cerr << "failed: frame marker " << number << " bit " << bit << '\n';
            return false;
        }
    }
    return true;
}

} // namespace

int main(int argc, char** argv)
{
    if (argc != 2 || (std::string(argv[1]) != "1080p" && std::string(argv[1]) != "4k")) {
        std::cerr << "usage: ege_window_benchmark 1080p|4k\n";
        return 1;
    }
    const bool    fullHD = std::string(argv[1]) == "1080p";
    const int     width  = fullHD ? 1920 : 3840;
    const int     height = fullHD ? 1080 : 2160;
    std::string   reason;
    perf::Samples samples{};
    perf::Display display;
    {
        Desktop desktop;
        if (!desktop.available()) {
            std::cerr << "unmeasured: no native desktop (or EGE_HEADLESS=1)\n";
            return 77;
        }
#if defined(__APPLE__)
        if (!window_benchmark::macWindowFits(width, height, reason)) {
            std::cerr << "unmeasured: " << reason << '\n';
            return 77;
        }
#elif defined(_WIN32)
        // CW_USEDEFAULT cascades successive launches. The recorded client origin
        // must match across SDKs, and even a fitting window can otherwise be clipped.
        RECT workArea{};
        if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0)) {
            std::cerr << "failed: cannot query the primary monitor work area\n";
            return 1;
        }
        ege::setinitmode(ege::INIT_ANIMATION, workArea.left, workArea.top);
#endif
        ege::initgraph(width, height, ege::INIT_ANIMATION);
        const WindowGuard window;
        if (!ege::is_run() || !ege::getHWnd()) {
            std::cerr << "failed: native window initialization\n";
            return 1;
        }

        int        status   = 77;
        const auto deadline = perf::Clock::now() + std::chrono::seconds(2);
        do {
            ege::delay_ms(0);
            if (!ege::is_run()) {
                std::cerr << "failed: window closed while preparing the scene\n";
                return 1;
            }
            status = desktop.inspect(width, height, display, reason);
            if (status != 77) {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        } while (perf::Clock::now() < deadline);
        if (status != 0) {
            std::cerr << (status == 77 ? "unmeasured: " : "failed: ") << reason << '\n';
            return status;
        }

        ege::setbkcolor(ege::BLACK);
        ege::cleardevice();
        ege::setfillcolor(EGERGB(13, 31, 47));
        for (int y = 64; y + 16 < height; y += 32) {
            ege::bar(0, y, width, y + 16);
        }
        const ege::color_t marker = EGERGB(51, 102, 153);
        ege::putpixel(width - 1, height - 1, marker);
        const auto checkFrame = [&]() {
            // The public event pump can present again; frame IDs allow observation to deduplicate it.
            ege::delay_ms(0);
            if (!ege::is_run()) {
                std::cerr << "failed: window closed after refresh\n";
                return false;
            }
            if (ege::getwidth() != width || ege::getheight() != height ||
                (ege::getpixel(width - 1, height - 1) & 0x00ffffffU) != (marker & 0x00ffffffU))
            {
                std::cerr << "failed: canvas or scene changed during sampling\n";
                return false;
            }
            return true;
        };
        const auto checkEnvironment = [&]() {
            perf::Display current;
            std::string   error;
            if (desktop.inspect(width, height, current, error) != 0) {
                std::cerr << "failed: " << error << '\n';
                return false;
            }
            if (current.mode != display.mode || current.scale != display.scale || current.pixels != display.pixels ||
                current.refreshHz != display.refreshHz)
            {
                std::cerr << "failed: window environment changed during sampling\n";
                return false;
            }
            return true;
        };

        static_assert(perf::warmup + perf::batches * perf::iterations <= 256, "Frame IDs use eight bits");
        int number = 0;
        for (int i = 0; i < perf::warmup; ++i) {
            if (!drawFrameNumber(number++)) {
                return 1;
            }
            ege::flushwindow();
            if (!checkFrame()) {
                return 1;
            }
        }
        for (auto& batch : samples) {
            if (!checkEnvironment()) {
                return 1;
            }
            perf::Clock::time_point first, last;
            for (int i = 0; i < perf::iterations; ++i) {
                if (!drawFrameNumber(number++)) {
                    return 1;
                }
                const auto begin = perf::Clock::now();
                ege::flushwindow();
                const auto end = perf::Clock::now();
                if (i == 0) {
                    first = begin;
                }
                last          = end;
                const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin).count();
                if (ns <= 0) {
                    std::cerr << "failed: non-positive refresh duration\n";
                    return 1;
                }
                batch.frameNs[i]  = ns;
                batch.elapsedNs  += ns;
                if (!checkFrame()) {
                    return 1;
                }
            }
            batch.wallNs = std::chrono::duration_cast<std::chrono::nanoseconds>(last - first).count();
            if (!checkEnvironment()) {
                return 1;
            }
        }
    }
    std::cout << "submission timing complete; physical desktop and display frame rate require observation\n";
    return perf::writeRecord("window", argv[1], samples, display) ? 0 : 1;
}
