#include "test_support.h"

#include <algorithm>
#include <vector>

namespace
{
using namespace ege;
using ege_test::Image;
constexpr int     width = 80, height = 64;
constexpr color_t paper = EGERGB(12, 36, 57);
constexpr color_t ink   = EGERGB(237, 77, 49);
constexpr color_t fill  = EGERGB(20, 200, 108);
constexpr color_t rgb   = 0x00ffffffU;

void checkCurrentState()
{
    // A caller may request just the bounds or only the clip flag.
    int x = -1, y = -1, right = -1, bottom = -1, clip = -1;
    getviewport(&x, &y, nullptr, nullptr);
    getviewport(nullptr, nullptr, &right, &bottom, &clip);
    EGE_CHECK_EQ(x, 4);
    EGE_CHECK_EQ(y, 3);
    EGE_CHECK_EQ(right, 76);
    EGE_CHECK_EQ(bottom, 61);
    EGE_CHECK_EQ(clip, 1);
    EGE_CHECK_EQ(getbkcolor(), paper);
    EGE_CHECK_EQ(getlinecolor(), ink);
    EGE_CHECK_EQ(getfillcolor(), fill);
    EGE_CHECK_EQ(gettextcolor(), WHITE);
    EGE_CHECK_EQ(GetBkMode(getHDC()), TRANSPARENT);
    EGE_CHECK_EQ(GetBkColor(getHDC()), RGB(12, 36, 57));

    int style = -1, thickness = -1;
    getlinestyle(&style);
    getlinestyle(nullptr, nullptr, &thickness);
    EGE_CHECK_EQ(style, SOLID_LINE);
    EGE_CHECK_EQ(thickness, 1);
    EGE_CHECK_EQ(getlinecap(), LINECAP_FLAT);
    EGE_CHECK_EQ(getlinejoin(), LINEJOIN_BEVEL);
    EGE_CHECK_EQ(getx(), 10);
    EGE_CHECK_EQ(gety(), 6);
    const auto pos = ege_transform_calc(2, 3);
    EGE_CHECK_EQ(pos.x, 13);
    EGE_CHECK_EQ(pos.y, 14);
}

// The same operation may be directed explicitly or go to the current target.
// Neither path should pick up the other image's viewport, pen, brush or matrix.
void drawPanel(PIMAGE dest)
{
    setbkcolor_f(paper, dest);
    cleardevice(dest);
    setviewport(4, 3, 76, 61, 1, dest);
    setfontbkcolor(paper, dest);
    setbkmode(TRANSPARENT, dest);
    settextcolor(WHITE, dest);
    setlinecolor(ink, dest);
    setlinestyle(SOLID_LINE, 0, 1, dest);
    setlinecap(LINECAP_FLAT, dest);
    setlinejoin(LINEJOIN_BEVEL, dest);
    setfillstyle(SOLID_FILL, fill, dest);
    clearviewport(dest);
    bar(1, 1, 15, 9, dest);
    moveto(2, 2, dest);
    moverel(1, 1, dest);
    lineto(10, 3, dest);
    linerel(0, 3, dest);

    ege_enable_aa(false, dest);
    ege_transform_reset(dest);
    ege_transform_translate(9, 8, dest);
    ege_transform_scale(2, 2, dest);
    ege_transform_matrix saved{};
    ege_get_transform(&saved, dest);
    ege_transform_rotate(90, dest);
    ege_set_transform(&saved, dest);
    ege_setpattern_lineargradient(0, 8, ink, 24, 8, fill, dest);
    ege_fillroundrect(0, 6, 24, 10, 3, dest);
    ege_setpattern_none(dest);
    ege_roundrect(0, 6, 24, 10, 3, dest);
    ege_line(12, 6, 12, 16, dest);
    const ege_point triangle[] = {{1, 18}, {8, 18}, {4, 23}};
    ege_fillpoly(3, triangle, dest);
    ege_polygon(3, triangle, dest);
    ege_ellipse(10, 18, 5, 5, dest);
    ege_fillpie(17, 18, 5, 5, 0, 180, dest);
    ege_arc(17, 18, 5, 5, 180, 180, dest);
}

std::vector<color_t> snapshot(PCIMAGE image)
{
    GdiFlush();
    const auto* pixels = ege_test::checkedBuffer("panel", image, width, height);
    if (!pixels) {
        return {};
    }
    return {pixels, pixels + width * height};
}

void testSwitch(PIMAGE first, PIMAGE second)
{
    EGE_CHECK_EQ(settarget(first), grOk);
    drawPanel(nullptr);
    checkCurrentState();
    const auto original = snapshot(first);
    if (original.empty()) {
        return;
    }
    // Physical samples independent of the reference rendering. The first
    // rectangle uses the viewport. The gradient also uses the GDI+ transform.
    EGE_CHECK_EQ(original[0], paper);
    EGE_CHECK_EQ(original[8 * width + 10] & rgb, fill & rgb);
    EGE_CHECK_EQ(original[6 * width + 9] & rgb, ink & rgb);
    const auto left = original[30 * width + 16], right = original[30 * width + 51];
    EGE_CHECK(EGEGET_R(left) > EGEGET_R(right));
    EGE_CHECK(EGEGET_G(left) < EGEGET_G(right));

    EGE_CHECK_EQ(settarget(second), grOk);
    setbkcolor_f(BLUE);
    cleardevice();
    setviewport(1, 2, 20, 22, 0);
    setcolor(YELLOW);
    setfillcolor(RED);
    moveto(12, 13);
    ege_transform_reset();
    ege_transform_translate(2, 5);
    const auto untouched = snapshot(second);
    Image      explicitPanel(width, height);
    if (!EGE_CHECK(explicitPanel.value != nullptr)) {
        return;
    }
    drawPanel(explicitPanel.value);
    EGE_CHECK(gettarget() == second);
    EGE_CHECK(snapshot(explicitPanel.value) == original);
    EGE_CHECK(snapshot(second) == untouched);
    EGE_CHECK_EQ(getlinecolor(), YELLOW);
    EGE_CHECK_EQ(getfillcolor(), RED);
    EGE_CHECK_EQ(getx(), 12);
    EGE_CHECK_EQ(gety(), 13);
    EGE_CHECK_EQ(ege_transform_calc(0, 0).x, 2);
    ege_test::checkViewport("inactive panel", first, 4, 3, 76, 61, 1);
    EGE_CHECK_EQ(settarget(first), grOk);
    checkCurrentState();
    EGE_CHECK(snapshot(first) == original);
}

void testPixelRoutes(PIMAGE target, PCIMAGE other)
{
    const auto untouched = snapshot(other);
    settarget(target);
    setviewport(4, 3, 12, 5, 1);
    setbkcolor_f(BLACK);
    cleardevice();
    // The two rows must match. The fast variants take absolute coordinates.
    const int logical[]  = {0, 0, static_cast<int>(ink), 1, 0, static_cast<int>(fill)};
    const int physical[] = {4, 4, static_cast<int>(ink), 5, 4, static_cast<int>(fill)};
    putpixels(2, logical);
    putpixels_f(2, physical);
    putpixel_savealpha(2, 0, ink);
    putpixel_savealpha_f(6, 4, ink);
    putpixel_withalpha(3, 0, fill);
    putpixel_withalpha_f(7, 4, fill);
    putpixel_alphablend(4, 0, ink);
    putpixel_alphablend_f(8, 4, ink);
    putpixel_alphablend(5, 0, fill, static_cast<unsigned char>(255));
    putpixel_alphablend_f(9, 4, fill, static_cast<unsigned char>(255));
    const auto result = snapshot(target);
    if (result.empty()) {
        return;
    }
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const color_t expected = y >= 3 && y <= 4 && x >= 4 && x <= 9 ? (x % 2 ? fill : ink) : BLACK;
            if (!EGE_CHECK_EQ(result[y * width + x] & rgb, expected & rgb)) {
                std::cerr << "pixel at (" << x << ',' << y << ")\n";
                return;
            }
        }
    }
    EGE_CHECK(snapshot(other) == untouched);
}
} // namespace

int main()
{
    Image first(width, height), second(width, height);
    if (EGE_CHECK(first.value && second.value)) {
        PIMAGE old = gettarget();
        testSwitch(first.value, second.value);
        testPixelRoutes(second.value, first.value);
        EGE_CHECK_EQ(settarget(old), grOk);
    }
    return ege_test::finish("api.target_state");
}
