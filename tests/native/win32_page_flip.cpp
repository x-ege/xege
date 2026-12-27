#include <graphics.h>
#include <windows.h>

#include <chrono>
#include <cstdio>
#include <thread>

namespace
{
constexpr int          width = 160, height = 120;
constexpr int          x = 31, y = 23;
constexpr ege::color_t red   = EGERGB(213, 44, 36);
constexpr ege::color_t green = EGERGB(32, 191, 77);
constexpr ege::color_t blue  = EGERGB(25, 80, 210);
constexpr ege::color_t gold  = EGERGB(234, 184, 24);

bool desktopAvailable()
{
    USEROBJECTFLAGS flags{};
    if (!GetUserObjectInformationW(GetProcessWindowStation(), UOI_FLAGS, &flags, sizeof(flags), nullptr) ||
        !(flags.dwFlags & WSF_VISIBLE))
    {
        return false;
    }
    const HDESK desk = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!desk) {
        return false;
    }
    CloseDesktop(desk);
    return true;
}

bool viewportMatches(int left, int top, int right, int bottom)
{
    ege::viewporttype view{};
    ege::window_getviewport(&view);
    int l = -1, t = -1, r = -1, b = -1;
    ege::window_getviewport(&l, nullptr, &r, nullptr);
    ege::window_getviewport(nullptr, &t, nullptr, &b);
    return l == left && t == top && r == right && b == bottom && view.left == l && view.top == t && view.right == r &&
        view.bottom == b;
}

// Read only a marker in our own client DC. Poll without drawing again so
// an explicit flush cannot hide a missing paint or a wrong source offset.
bool checkClient(HWND hwnd, const char* step, ege::color_t visible)
{
    const COLORREF expected = RGB(EGEGET_R(visible), EGEGET_G(visible), EGEGET_B(visible));
    COLORREF       actual   = CLR_INVALID;
    const auto     deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    do {
        const HDC dc = GetDC(hwnd);
        if (dc) {
            actual = GetPixel(dc, x, y);
            ReleaseDC(hwnd, dc);
            if (actual == expected) {
                return true;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    } while (std::chrono::steady_clock::now() < deadline);
    std::fprintf(stderr, "%s: client COLORREF 0x%08lX, expected 0x%08lX\n", step, actual, expected);
    return false;
}

bool checkPages(HWND hwnd, const char* step, ege::color_t active, ege::color_t visible)
{
    const auto pixel = ege::getpixel(x, y);
    if (pixel != active) {
        std::fprintf(stderr, "%s: active marker 0x%08X, expected 0x%08X\n", step, unsigned(pixel), unsigned(active));
        return false;
    }
    ege::flushwindow();
    return checkClient(hwnd, step, visible);
}

bool testPages(HWND hwnd)
{
    ege::putpixel(x, y, red);
    if (!checkPages(hwnd, "initial page", red, red)) {
        return false;
    }
    ege::setactivepage(1);
    ege::putpixel(x, y, green);
    if (!checkPages(hwnd, "draw offscreen", green, red)) {
        return false;
    }

    ege::swappage();
    if (!checkPages(hwnd, "first flip", red, green)) {
        return false;
    }
    ege::putpixel(x, y, blue);
    if (!checkPages(hwnd, "write hidden page", blue, green)) {
        return false;
    }
    ege::swappage();
    if (!checkPages(hwnd, "second flip", green, blue)) {
        return false;
    }

    // The two additional pages can be selected independently of the flip pair.
    ege::setvisualpage(2);
    ege::setactivepage(2);
    ege::putpixel(x, y, gold);
    if (!checkPages(hwnd, "page 2", gold, gold)) {
        return false;
    }
    ege::setactivepage(3);
    ege::putpixel(x, y, red);
    if (!checkPages(hwnd, "page 3 hidden", red, gold)) {
        return false;
    }
    ege::setvisualpage(3);
    ege::setactivepage(0);
    if (!checkPages(hwnd, "restore page 0", blue, red)) {
        return false;
    }
    ege::setvisualpage(1);
    return checkPages(hwnd, "restore page 1", blue, green);
}

bool checkSize(HWND hwnd, const char* step, int w, int h)
{
    RECT client{};
    if (GetClientRect(hwnd, &client) && client.right == w && client.bottom == h) {
        return true;
    }
    std::fprintf(stderr, "%s: client %ldx%ld, expected %dx%d\n", step, client.right, client.bottom, w, h);
    return false;
}

bool testViewport(HWND hwnd)
{
    if (!viewportMatches(0, 0, width, height)) {
        return false;
    }
    // The chosen pixel is distinct at the viewport origin and the canvas origin.
    constexpr int left = 8, top = 6;
    ege::setactivepage(2);
    ege::putpixel(x + left, y + top, green);
    ege::setvisualpage(2);
    ege::window_setviewport(left, top, left + 80, top + 50);
    if (!viewportMatches(left, top, left + 80, top + 50)) {
        return false;
    }
    bool ok = checkSize(hwnd, "crop", 80, 50);
    ege::flushwindow();
    ok = checkSize(hwnd, "flush", 80, 50) && ok;
    ok = checkClient(hwnd, "cropped page", green) && ok;

    // Transposing a rectangle of unchanged area must still resize the HWND.
    ege::window_setviewport(left, top, left + 50, top + 80);
    if (!viewportMatches(left, top, left + 50, top + 80)) {
        return false;
    }
    ok = checkSize(hwnd, "transpose", 50, 80) && ok;
    ege::setactivepage(3);
    ege::putpixel(x + left, y + top, blue);
    ege::setvisualpage(3);
    ege::delay_ms(0);
    ok = checkSize(hwnd, "update", 50, 80) && ok;
    ok = checkClient(hwnd, "cropped update", blue) && ok;
    if (!viewportMatches(left, top, left + 50, top + 80)) {
        return false;
    }

    // WM_PAINT is suppressed in manual mode. Give the repaint a fresh marker.
    ege::setrendermode(ege::RENDER_AUTO);
    ege::putpixel(x + left, y + top, gold);
    if (!RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW)) {
        return false;
    }
    ok = checkClient(hwnd, "cropped repaint", gold) && ok;

    ege::window_setviewport(0, 0, width, height);
    ege::flushwindow();
    ok = viewportMatches(0, 0, width, height) && checkSize(hwnd, "restore", width, height) &&
        checkClient(hwnd, "restored page", red) && ok;

    // Resizing the backing pages should discard the previous crop and its offset.
    ege::setrendermode(ege::RENDER_MANUAL);
    ege::window_setviewport(left, top, left + 80, top + 50);
    ege::resizewindow(120, 90);
    ege::putpixel(x, y, green);
    ege::putpixel(x + left, y + top, blue);
    ege::delay_ms(0);
    return viewportMatches(0, 0, 120, 90) && checkSize(hwnd, "resize", 120, 90) &&
        checkClient(hwnd, "resized page", green) && ok;
}
} // namespace

int main()
{
    if (!desktopAvailable()) {
        std::fputs("No accessible input desktop\n", stderr);
        return 77;
    }
    ege::initgraph(
        width, height, ege::INIT_NOBORDER | ege::INIT_TOPMOST | ege::INIT_NOFORCEEXIT | ege::INIT_RENDERMANUAL);
    const HWND hwnd = ege::getHWnd();
    if (!hwnd || !IsWindow(hwnd)) {
        std::fputs("No Win32 page flip window\n", stderr);
        return 1;
    }
    const bool pages    = testPages(hwnd);
    const bool viewport = testViewport(hwnd);
    ege::closegraph();
    if (!viewport) {
        std::fputs("Window viewport contract failed\n", stderr);
    }
    if (!pages || !viewport) {
        return 1;
    }
    std::puts("Page flip contract passed");
    std::fflush(stdout);
    return 0;
}
