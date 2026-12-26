#include "test_support.h"

#include <chrono>
#include <thread>

#if defined(__APPLE__)
extern "C" bool egeTestHasWindowServerSession();
extern "C" void egeTestResizeNativeWindow(void* nativeWindow, int width, int height);
#elif defined(__linux__)
#include <X11/Xlib.h>
#endif

namespace {

bool resizeFromSystem(HWND window, int width, int height)
{
#if defined(__APPLE__)
    egeTestResizeNativeWindow(window, width, height);
#elif defined(__linux__)
    Display* display = XOpenDisplay(nullptr);
    if (!EGE_CHECK(display != nullptr)) {
        return false;
    }
    XResizeWindow(display, reinterpret_cast<std::uintptr_t>(window), width, height);
    XCloseDisplay(display);
#endif
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    do {
        ege::delay_ms(0);
        if (ege::getwidth() == width && ege::getheight() == height) {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    } while (std::chrono::steady_clock::now() < deadline);
    std::cerr << "native resize expected=" << width << 'x' << height
              << " actual=" << ege::getwidth() << 'x' << ege::getheight() << '\n';
    return false;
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
    ege::initgraph(160, 120, ege::INIT_NOFORCEEXIT);
    HWND window = ege::getHWnd();
    if (!EGE_CHECK(window != nullptr)) {
        return 1;
    }

    const ege::color_t marker = EGERGB(51, 102, 153);
    ege::setbkcolor(ege::BLACK);
    ege::cleardevice();
    ege::putpixel(12, 12, marker);
    ege::flushwindow();
    EGE_CHECK_EQ(ege::getpixel(12, 12), marker);

    // A system resize preserves the overlap, whereas resizewindow clears the page.
    std::cout << "native resize 240x160" << std::endl;
    if (EGE_CHECK(resizeFromSystem(window, 240, 160))) {
        EGE_CHECK_EQ(ege::getpixel(12, 12) & 0x00ffffffU, 0x336699U);
        EGE_CHECK_EQ(ege::getpixel(200, 120) & 0x00ffffffU, 0U);
    }
    std::cout << "resizewindow 256x192" << std::endl;
    ege::putpixel(12, 12, marker);
    EGE_CHECK_EQ(ege::getpixel(12, 12), marker);
    ege::resizewindow(256, 192);
    EGE_CHECK_EQ(ege::getwidth(), 256);
    EGE_CHECK_EQ(ege::getheight(), 192);
    EGE_CHECK_EQ(ege::getpixel(12, 12) & 0x00ffffffU, 0U);
    ege::closegraph();
    return ege_test::finish("window resize");
}
