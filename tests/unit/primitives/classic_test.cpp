#include "test_support.h"

#include <cstring>

namespace
{

using ege::color_t;
using ege::PIMAGE;

constexpr int     kSize      = 48;
constexpr color_t rgb        = 0xffffffU;
const color_t     background = EGERGB(11, 23, 39);
const color_t     pen        = EGERGB(216, 63, 4);
const color_t     brush      = EGERGB(5, 176, 73);

void pixel(const char* name, PIMAGE image, int x, int y, color_t expected)
{
    const color_t actual = ege::getbuffer(image)[y * kSize + x] & rgb;
    if (actual != (expected & rgb)) {
        std::cerr << name << " at (" << x << ',' << y << "): ";
        EGE_CHECK_EQ(actual, expected & rgb);
    }
}

int count(PIMAGE image, int left, int top, int right, int bottom, color_t expected)
{
    const color_t* buffer  = ege::getbuffer(image);
    int            matches = 0;
    for (int y = top; y < bottom; ++y) {
        for (int x = left; x < right; ++x) {
            matches += (buffer[y * kSize + x] & rgb) == (expected & rgb);
        }
    }
    return matches;
}

void testCurrentPosition(PIMAGE image)
{
    ege::cleardevice(image);
    ege::moveto(8, 5, image);
    ege::moverel(-3, 3, image);
    EGE_CHECK_EQ(ege::getx(image), 5);
    EGE_CHECK_EQ(ege::gety(image), 8);
    EGE_CHECK_EQ(count(image, 0, 0, kSize, kSize, background), kSize * kSize);
    ege::lineto(35, 8, image);
    ege::linerel(0, 24, image);
    ege::lineto_f(5, 32, image);
    ege::linerel_f(0, -24, image);
    EGE_CHECK_EQ(ege::getx(image), 5);
    EGE_CHECK_EQ(ege::gety(image), 8);
    color_t expected[kSize][kSize];
    for (int y = 0; y < kSize; ++y) {
        for (int x = 0; x < kSize; ++x) {
            const bool horizontal = (y == 8 || y == 32) && x >= 5 && x <= 35;
            const bool vertical   = (x == 5 || x == 35) && y >= 8 && y <= 32;
            expected[y][x]        = (horizontal || vertical) ? pen : background;
        }
    }
    ege_test::checkPixels("lineto/linerel closed contour", image, expected, rgb);

    ege::setlinestyle(ege::NULL_LINE, 0, 1, image);
    ege::lineto(18, 30, image);
    ege::linerel(-3, -6, image);
    EGE_CHECK_EQ(ege::getx(image), 15);
    EGE_CHECK_EQ(ege::gety(image), 24);
    ege_test::checkPixels("NULL_LINE moves the cursor without drawing", image, expected, rgb);
    ege::setlinestyle(ege::SOLID_LINE, 0, 1, image);
}

void testFloatLines(PIMAGE image)
{
    ege::cleardevice(image);
    ege::line_f(-8, 6, 56, 6, image);
    ege::line_f(55, 34, -9, 34, image);
    ege::line_f(8, -4, 8, 56, image);
    ege::line_f(41, 52, 41, -2, image);
    ege::line_f(-6, 4, -2, 20, image);
    ege::line_f(55, 20, 49, 4, image);
    ege::line_f(0, -3, 18, -1, image);
    ege::line_f(1, 49, 20, 54, image);
    ege::line_f(15, 24, 25, 14, image);
    ege::line_f(33, 30, 27, 24, image);
    color_t expected[kSize][kSize];
    for (int y = 0; y < kSize; ++y) {
        for (int x = 0; x < kSize; ++x) {
            const bool axes = y == 6 || y == 34 || x == 8 || x == 41;
            // The final point is excluded in the direction of travel.
            const bool diagonals = (x + y == 39 && x >= 15 && x < 25) || (y == x - 3 && x > 27 && x <= 33);
            expected[y][x]       = axes || diagonals ? pen : background;
        }
    }
    ege_test::checkPixels("line_f clipping and reversed endpoints", image, expected, rgb);
}

void testSegments(PIMAGE image)
{
    ege::cleardevice(image);
    const int segments[] = {4, 4, 36, 4, 36, 32, 4, 32};
    ege::drawlines(2, nullptr, image);
    ege::drawlines(0, segments, image);
    EGE_CHECK_EQ(count(image, 0, 0, kSize, kSize, background), kSize * kSize);
    PIMAGE previous = ege::gettarget();
    EGE_CHECK_EQ(ege::settarget(image), ege::grOk);
    ege::drawlines(2, segments);
    EGE_CHECK_EQ(ege::settarget(previous), ege::grOk);
    pixel("drawlines first", image, 16, 4, pen);
    pixel("drawlines second", image, 16, 32, pen);
    pixel("drawlines disconnected", image, 36, 20, background);

    const int vertices[] = {4, 4, 36, 4, 36, 32, 4, 32, 4, 4};
    for (int n : {4, 5}) {
        ege::cleardevice(image);
        ege::drawpoly(n, vertices, image);
        pixel("drawpoly right", image, 36, 20, pen);
        pixel("drawpoly closing edge", image, 4, 18, n == 5 ? pen : background);
        pixel("drawpoly interior", image, 12, 14, background);
    }
    ege::cleardevice(image);
    ege::solidpoly(4, vertices, image);
    EGE_CHECK_EQ(count(image, 5, 5, 36, 32, brush), 31 * 27);
    EGE_CHECK_EQ(count(image, 0, 0, kSize, kSize, pen), 0);

    ege::cleardevice(image);
    const int cubic[] = {6, 36, 6, 4, 38, 4, 38, 36, 46, 46, 2, 46};
    ege::drawbezier(4, cubic, image);
    // At t=1/2 the cubic passes through (22,12), away from both the hull and chord.
    EGE_CHECK(count(image, 21, 11, 24, 14, pen) > 0);
    pixel("drawbezier control polygon", image, 22, 4, background);
    pixel("drawbezier chord", image, 22, 36, background);
    color_t expected[kSize][kSize];
    std::memcpy(expected, ege::getbuffer(image), sizeof(expected));
    for (int n : {5, 6}) {
        ege::cleardevice(image);
        ege::drawbezier(n, cubic, image);
        ege_test::checkPixels("drawbezier ignores incomplete tail", image, expected, rgb);
    }
}

enum class Paint
{
    outline,
    filled,
    solid
};

void testShapes(PIMAGE image)
{
    const auto check = [&](const char* name, Paint mode, int edgeX, int edgeY, int innerX, int innerY) {
        pixel(name, image, innerX, innerY, mode == Paint::outline ? background : brush);
        const color_t edge = mode == Paint::solid ? brush : pen;
        if (!EGE_CHECK(count(image, edgeX - 1, edgeY - 1, edgeX + 2, edgeY + 2, edge) > 0)) {
            std::cerr << name << " missing rim near (" << edgeX << ',' << edgeY << ")\n";
        }
        if (mode != Paint::filled) {
            EGE_CHECK_EQ(count(image, 0, 0, kSize, kSize, mode == Paint::outline ? brush : pen), 0);
        }
        pixel(name, image, 8, 10, background);
        pixel(name, image, 40, 38, background);
        ege::cleardevice(image);
    };
    ege::cleardevice(image);
    ege::roundrect(8, 10, 40, 38, 8, image);
    check("roundrect", Paint::outline, 24, 10, 24, 24);
    ege::fillroundrect(8, 10, 40, 38, 8, image);
    check("fillroundrect", Paint::filled, 24, 10, 24, 24);
    ege::solidroundrect(8, 10, 40, 38, 8, image);
    check("solidroundrect", Paint::solid, 24, 10, 24, 24);
    ege::solidroundrect(8, 10, 40, 38, 10, 6, image);
    check("solidroundrect xy", Paint::solid, 8, 24, 24, 24);
    ege::circlef(24, 24, 14, image);
    check("circlef", Paint::outline, 24, 10, 24, 24);
    ege::fillcirclef(24, 24, 14, image);
    check("fillcirclef", Paint::filled, 24, 10, 24, 24);
    ege::solidcircle(24, 24, 14, image);
    check("solidcircle", Paint::solid, 24, 10, 24, 24);
    ege::solidcirclef(24, 24, 14, image);
    check("solidcirclef", Paint::solid, 24, 10, 24, 24);
    ege::fillellipsef(24, 24, 16, 9, image);
    check("fillellipsef", Paint::filled, 24, 15, 24, 24);
    ege::solidellipse(24, 24, 16, 9, image);
    check("solidellipse", Paint::solid, 24, 15, 24, 24);
    ege::solidellipsef(24, 24, 16, 9, image);
    check("solidellipsef", Paint::solid, 24, 15, 24, 24);

    const auto quadrant = [&](const char* name, Paint mode, bool arcOnly = false) {
        pixel(name, image, 19, 19, background);
        pixel(name, image, 29, 29, background);
        pixel(name, image, 19, 29, background);
        if (mode != Paint::solid) {
            EGE_CHECK_EQ(count(image, 30, 23, 31, 26, pen), arcOnly ? 0 : 1);
        }
        check(name, mode, 34, 14, 29, 19);
    };
    ege::arc(24, 24, 0, 90, 14, image);
    quadrant("arc", Paint::outline, true);
    ege::arcf(24, 24, 0, 90, 14, image);
    quadrant("arcf", Paint::outline, true);
    ege::pie(24, 24, 0, 90, 14, 14, image);
    quadrant("pie", Paint::outline);
    ege::pief(24, 24, 0, 90, 14, 14, image);
    quadrant("pief", Paint::outline);
    ege::pieslice(24, 24, 0, 90, 14, image);
    quadrant("pieslice", Paint::filled);
    ege::pieslicef(24, 24, 0, 90, 14, image);
    quadrant("pieslicef", Paint::filled);
    ege::solidpie(24, 24, 0, 90, 14, 14, image);
    quadrant("solidpie", Paint::solid);
    ege::solidpief(24, 24, 0, 90, 14, 14, image);
    quadrant("solidpief", Paint::solid);
}

void testFlood(PIMAGE image)
{
    for (bool surface : {false, true}) {
        color_t pixels[kSize][kSize];
        for (int y = 0; y < kSize; ++y) {
            for (int x = 0; x < kSize; ++x) {
                const bool frame = x >= 4 && x <= 40 && y >= 6 && y <= 36;
                const bool wall  = x == 4 || x == 20 || x == 40 || y == 6 || y == 36;
                pixels[y][x]     = frame && wall ? pen : background;
            }
        }
        // A different-coloured island is reachable by border fill only.
        pixels[25][10] = EGERGB(67, 142, 236);
        if (!ege_test::writePixels(image, pixels)) {
            return;
        }
        if (surface) {
            ege::floodfillsurface(8, 8, background, image);
        } else {
            ege::floodfill(8, 8, static_cast<int>(pen), image);
        }
        for (int y = 7; y < 36; ++y) {
            for (int x = 5; x < 20; ++x) {
                if (!surface || pixels[y][x] == background) {
                    pixels[y][x] = brush;
                }
            }
        }
        ege_test::checkPixels(surface ? "floodfillsurface" : "floodfill", image, pixels, rgb);
    }
}

void testBars(PIMAGE image)
{
    for (int top : {0, 1}) {
        ege::cleardevice(image);
        ege::bar3d(6, 12, 30, 36, 6, top, image);
        pixel("bar3d front", image, 18, 24, brush);
        pixel("bar3d right", image, 36, 18, pen);
        pixel("bar3d top", image, 20, 6, top ? pen : background);
        pixel("bar3d outside", image, 38, 18, background);
    }
    ege::cleardevice(image);
    ege::setfillstyle(ege::EMPTY_FILL, brush, image);
    ege::fillrect(6, 6, 35, 35, image);
    pixel("EMPTY_FILL interior", image, 18, 18, background);
    pixel("EMPTY_FILL border", image, 6, 18, pen);
    ege::setfillstyle(ege::LINE_FILL, brush, image);
    ege::solidrect(8, 8, 33, 33, image);
    const int painted = count(image, 10, 10, 30, 30, brush);
    EGE_CHECK(painted > 0 && painted < 400);
}

} // namespace

int main()
{
    ege_test::Image canvas(kSize, kSize);
    PIMAGE          image = canvas.value;
    if (ege_test::checkedBuffer("classic", image, kSize, kSize)) {
        ege::setbkcolor(background, image);
        ege::setlinecolor(pen, image);
        ege::setfillstyle(ege::SOLID_FILL, brush, image);
        ege::setlinestyle(ege::SOLID_LINE, 0, 1, image);
        testCurrentPosition(image);
        testFloatLines(image);
        testSegments(image);
        testShapes(image);
        testFlood(image);
        testBars(image);
    }
    return ege_test::finish("api.classic");
}
