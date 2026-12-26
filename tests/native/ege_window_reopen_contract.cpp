#include "test_support.h"

#if defined(__APPLE__)
extern "C" bool egeTestHasWindowServerSession();
extern "C" bool egeTestNativeWindowBorderless(void* nativeWindow);
#elif defined(__linux__)
#include <X11/Xlib.h>
#endif

namespace
{

bool isBorderless(HWND window)
{
#if defined(_WIN32)
    EGE_CHECK(::IsWindow(window));
    return (::GetWindowLongPtrW(window, GWL_STYLE) & WS_CAPTION) == 0;
#elif defined(__APPLE__)
    return egeTestNativeWindowBorderless(window);
#elif defined(__linux__)
    Display* display = XOpenDisplay(nullptr);
    if (!EGE_CHECK(display != nullptr)) {
        return false;
    }
    // Xvfb has no window manager. Check the client hint that requests no decorations.
    const Atom     hints  = XInternAtom(display, "_MOTIF_WM_HINTS", False);
    Atom           type   = None;
    int            format = 0;
    unsigned long  count = 0, remaining = 0;
    unsigned char* data = nullptr;
    const int result = XGetWindowProperty(display, reinterpret_cast<std::uintptr_t>(window), hints, 0, 5, False, hints,
        &type, &format, &count, &remaining, &data);
    EGE_CHECK_EQ(result, Success);
    const auto* values = reinterpret_cast<const unsigned long*>(data);
    const bool  borderless =
        type == hints && format == 32 && count >= 3 && values && (values[0] & 2) != 0 && values[2] == 0;
    if (data) {
        XFree(data);
    }
    XCloseDisplay(display);
    return borderless;
#endif
}

void checkCanvas(int width, int height)
{
    if (!EGE_CHECK_EQ(ege::getwidth(), width) || !EGE_CHECK_EQ(ege::getheight(), height)) {
        return;
    }
    const ege::color_t color = EGERGB(17, 34, 51);
    ege::putpixel(width - 1, height - 1, color);
    ege::delay_ms(0);
    EGE_CHECK_EQ(ege::getpixel(width - 1, height - 1), color);
}

} // namespace

int main()
{
#if defined(__APPLE__)
    if (!egeTestHasWindowServerSession()) {
        std::cout << "No WindowServer session\n";
        return 77;
    }
#endif
    for (auto mode : {ege::INIT_DEFAULT, ege::INIT_NOBORDER}) {
        const bool borderless = mode == ege::INIT_NOBORDER;
        std::cout << "initgraph 160x120 borderless=" << borderless << std::endl;
        ege::initgraph(160, 120, mode);
        HWND window = ege::getHWnd();
        if (!EGE_CHECK(window != nullptr)) {
            return 1;
        }
        EGE_CHECK_EQ(isBorderless(window), borderless);
        checkCanvas(160, 120);
        if (borderless) {
            std::cout << "resizewindow 192x144" << std::endl;
            ege::resizewindow(192, 144);
            checkCanvas(192, 144);
        }
        ege::closegraph();
        std::cout << "closegraph complete" << std::endl;
    }
    return ege_test::finish("window reopen");
}
