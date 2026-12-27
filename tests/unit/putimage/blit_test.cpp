#include "test_support.h"

#include <algorithm>
#include <cstdlib>
#include <initializer_list>

namespace
{

using ege::color_t;
using ege_test::checkPixels;
using ege_test::Image;
using ege_test::writePixels;

const color_t red   = EGERGB(255, 0, 0);
const color_t blue  = EGERGB(0, 0, 255);
const color_t green = EGERGB(0, 255, 0);

template <std::size_t H, std::size_t W> void fill(color_t (&pixels)[H][W], color_t color)
{
    for (auto& row : pixels) {
        std::fill_n(row, W, color);
    }
}

void testAlphaKey()
{
    const color_t sourcePixels[2][4] = {
        {green, red, EGEARGB(0, 0, 255, 0), red}, {red, EGEARGB(93, 0, 255, 0), red, green}};
    Image source(4, 2), target(5, 4);
    if (!writePixels(source.value, sourcePixels)) {
        return;
    }
    // A red source over blue gives exact integer channel values for every global opacity.
    for (int opacity : {0, 1, 128, 254, 255}) {
        color_t expected[4][5];
        fill(expected, EGEARGB(78, 0, 0, 255));
        if (!writePixels(target.value, expected)) {
            return;
        }
        EGE_CHECK_EQ(ege::putimage_alphatransparent(
                         target.value, source.value, -1, 1, green, static_cast<unsigned char>(opacity)),
            ege::grOk);
        const color_t mixed = EGEARGB(78, opacity, 0, 255 - opacity);
        expected[1][0] = expected[1][2] = expected[2][1] = mixed;
        checkPixels("alpha key with left clip", target.value, expected);
        EGE_CHECK_EQ(ege::putimage_alphatransparent(
                         target.value, source.value, 5, 0, green, static_cast<unsigned char>(opacity)),
            ege::grOk);
        checkPixels("alpha key outside", target.value, expected);
        checkPixels("alpha key source", source.value, sourcePixels);
    }
}

void testMaskIntersection()
{
    color_t sourcePixels[4][5], expected[5][7];
    fill(sourcePixels, red);
    fill(expected, blue);
    // Only the blue byte is the mask. Distinct pitches expose accidental reuse of either image stride.
    const color_t maskPixels[3][4] = {
        {0, 0, 0, 0}, {0, EGEARGB(255, 12, 43, 0), EGEARGB(0, 9, 34, 128), 255}, {0, 255, 64, 0}};
    Image source(5, 4), mask(4, 3), target(7, 5);
    if (!writePixels(source.value, sourcePixels) || !writePixels(mask.value, maskPixels) ||
        !writePixels(target.value, expected))
    {
        return;
    }
    EGE_CHECK_EQ(ege::putimage_alphafilter(target.value, source.value, 2, 1, nullptr, 1, 1, 4, 3), ege::grNullPointer);
    EGE_CHECK_EQ(ege::putimage_alphafilter(target.value, source.value, 2, 1, mask.value, 4, 0, 1, 2), ege::grOk);
    checkPixels("invalid or disjoint mask", target.value, expected);
    EGE_CHECK_EQ(ege::putimage_alphafilter(target.value, source.value, 2, 1, mask.value, 1, 1, 4, 3), ege::grOk);
    expected[1][3] = EGERGB(128, 0, 127);
    expected[1][4] = red;
    expected[2][2] = red;
    expected[2][3] = EGERGB(64, 0, 191);
    checkPixels("mask intersection", target.value, expected);
    checkPixels("mask unchanged", mask.value, maskPixels);
    checkPixels("masked source", source.value, sourcePixels);
}

void testPremultipliedTransfer()
{
    const color_t straight[2][3]      = {{red, EGEARGB(128, 255, 0, 0), 0}, {green, EGEARGB(64, 0, 255, 0), blue}};
    const color_t premultiplied[2][3] = {{red, EGEARGB(128, 128, 0, 0), 0}, {green, EGEARGB(64, 0, 64, 0), blue}};
    const color_t opaque[2][3]        = {{red, red, EGERGB(0, 0, 0)}, {green, green, blue}};
    Image         source(3, 2), target(6, 4);
    color_t       expected[4][6];
    fill(expected, blue);
    if (!writePixels(source.value, straight) || !writePixels(target.value, expected)) {
        return;
    }
    ege::image_convertcolor(source.value, ege::COLORTYPE_ARGB32, ege::COLORTYPE_PRGB32);
    checkPixels("premultiply", source.value, premultiplied);
    EGE_CHECK_EQ(ege::putimage_withalpha(target.value, source.value, 1, 1), ege::grOk);
    expected[1][1] = red;
    expected[1][2] = EGERGB(128, 0, 127);
    expected[2][1] = green;
    expected[2][2] = EGERGB(0, 64, 191);
    checkPixels("premultiplied source over", target.value, expected);
    EGE_CHECK_EQ(ege::putimage_withalpha(target.value, source.value, 0, 4), ege::grOk);
    checkPixels("premultiplied outside", target.value, expected);
    checkPixels("premultiplied source unchanged", source.value, premultiplied);
    ege::image_convertcolor(source.value, ege::COLORTYPE_PRGB32, ege::COLORTYPE_ARGB32);
    checkPixels("straight round trip", source.value, straight);
    ege::image_convertcolor(source.value, ege::COLORTYPE_ARGB32, ege::COLORTYPE_RGB32);
    checkPixels("force opaque", source.value, opaque);
    ege::image_convertcolor(source.value, ege::COLORTYPE_RGB32, ege::COLORTYPE_PRGB32);
    checkPixels("opaque to premultiplied", source.value, opaque);
    if (!writePixels(source.value, premultiplied)) {
        return;
    }
    ege::image_convertcolor(source.value, ege::COLORTYPE_PRGB32, ege::COLORTYPE_RGB32);
    checkPixels("unpremultiply and force opaque", source.value, opaque);
}

void testScaledViewport()
{
    Image   source(8, 8), target(12, 10);
    color_t pixels[8][8], before[10][12];
    for (auto& row : pixels) {
        std::fill_n(row, 4, red);
        std::fill_n(row + 4, 4, green);
    }
    if (!writePixels(source.value, pixels)) {
        return;
    }
    ege::setviewport(2, 3, 10, 7, 1, target.value);
    for (bool smooth : {false, true}) {
        fill(before, blue);
        if (!writePixels(target.value, before)) {
            return;
        }
        // Stretch the source 2x and clip to the central 8x4 area of the destination.
        EGE_CHECK_EQ(
            ege::putimage_withalpha(target.value, source.value, -4, -6, 16, 16, 0, 0, 8, 8, smooth), ege::grOk);
        const color_t* result = ege_test::checkedBuffer("scaled viewport", target.value, 12, 10);
        if (!result) {
            return;
        }
        for (int y = 0; y < 10; ++y) {
            const bool insideRow = y >= 3 && y < 7;
            bool       mixed     = false;
            for (int x = 0; x < 12; ++x) {
                const color_t actual = result[y * 12 + x];
                if (smooth && insideRow && x >= 4 && x <= 7) {
                    // The precise interpolation weights may vary. The opaque transition must mix
                    // the two colours monotonically without exposing the blue background.
                    const int     r = EGEGET_R(actual), g = EGEGET_G(actual);
                    const color_t previous = result[y * 12 + x - 1];
                    EGE_CHECK_EQ(EGEGET_B(actual), 0);
                    EGE_CHECK(std::abs(r + g - 255) <= 1);
                    EGE_CHECK(r <= static_cast<int>(EGEGET_R(previous)) && g >= static_cast<int>(EGEGET_G(previous)));
                    mixed = mixed || (r > 0 && g > 0);
                    continue;
                }
                const color_t wanted = insideRow && x >= 2 && x < 10 ? (x < 6 ? red : green) : blue;
                if (!EGE_CHECK_EQ(actual, wanted)) {
                    std::cerr << "scaled viewport at (" << x << ',' << y << ") smooth=" << smooth << '\n';
                }
            }
            if (smooth && insideRow) {
                EGE_CHECK(mixed);
            }
        }
        checkPixels("scaled source", source.value, pixels);
    }
}

void testKeyedZoom()
{
    const color_t pixels[2][3] = {{green, red, green}, {red, green, red}};
    Image         source(3, 2), target(8, 6);
    color_t       expected[6][8];
    fill(expected, blue);
    if (!writePixels(source.value, pixels) || !writePixels(target.value, expected)) {
        return;
    }
    EGE_CHECK_EQ(ege::putimage_rotatetransparent(target.value, source.value, 3, 2, 1, 1, green, 0.0f), ege::grOk);
    expected[1][3] = expected[2][2] = expected[2][4] = red;
    checkPixels("keyed rotation at zero degrees", target.value, expected);
    fill(expected, blue);
    if (!writePixels(target.value, expected)) {
        return;
    }
    EGE_CHECK_EQ(ege::putimage_rotatetransparent(target.value, source.value, 4, 3, 1, 0, 2, 2, 2, 1, green, 0.0f, 2.0f),
        ege::grOk);
    for (int y = 1; y < 5; ++y) {
        for (int x = 2; x < 6; ++x) {
            if ((x < 4) == (y < 3)) {
                expected[y][x] = red;
            }
        }
    }
    checkPixels("keyed subimage at double scale", target.value, expected);
    checkPixels("keyed source", source.value, pixels);
}

void testKeyedQuarterTurn()
{
    color_t pixels[5][5], before[9][9];
    fill(pixels, green);
    fill(before, blue);
    pixels[2][4] = red;
    Image source(5, 5), target(9, 9);
    if (!writePixels(source.value, pixels) || !writePixels(target.value, before)) {
        return;
    }
    const float halfPi = 1.5707963267948966f;
    EGE_CHECK_EQ(ege::putimage_rotatetransparent(target.value, source.value, 4, 4, 2, 2, green, halfPi), ege::grOk);
    const color_t* result = ege_test::checkedBuffer("keyed quarter turn", target.value, 9, 9);
    if (!result) {
        return;
    }
    // A clockwise quarter turn maps the marker two pixels to the right of the origin to two pixels below.
    EGE_CHECK_EQ(result[6 * 9 + 4], red);
    for (int y = 0; y < 9; ++y) {
        for (int x = 0; x < 9; ++x) {
            if (std::abs(x - 4) > 1 || std::abs(y - 6) > 1) {
                EGE_CHECK_EQ(result[y * 9 + x], blue);
            }
        }
    }
    checkPixels("quarter turn source", source.value, pixels);
}

void testBlur()
{
    Image   target(11, 9);
    color_t pixels[9][11] = {};
    pixels[4][5]          = red;
    pixels[4][1]          = blue;
    if (!writePixels(target.value, pixels)) {
        return;
    }
    EGE_CHECK_EQ(ege::imagefilter_blurring(target.value, 0, 255), ege::grOk);
    EGE_CHECK_EQ(ege::imagefilter_blurring(target.value, 64, 0), ege::grOk);
    EGE_CHECK_EQ(ege::imagefilter_blurring(target.value, 64, 255, 11, 0, 5, 5), ege::grInvalidRegion);
    checkPixels("blur no-op", target.value, pixels);
    for (int intensity : {64, 192}) {
        if (!writePixels(target.value, pixels)) {
            return;
        }
        EGE_CHECK_EQ(ege::imagefilter_blurring(target.value, intensity, 255, 2, 1, 7, 7), ege::grOk);
        // A single impulse reaches four axial neighbours at 64 and all eight neighbours at 192.
        color_t expected[9][11] = {};
        expected[4][1]          = blue;
        for (int y = 3; y <= 5; ++y) {
            for (int x = 4; x <= 6; ++x) {
                const int distance = std::abs(x - 5) + std::abs(y - 4);
                const int level    = distance == 0 ? 125 : intensity == 192 ? 14 : distance == 1 ? 30 : 0;
                expected[y][x]     = EGERGB(level, 0, 0);
            }
        }
        checkPixels(
            intensity == 64 ? "four-neighbour blur" : "eight-neighbour blur", target.value, expected, 0xFFFFFFU);
    }
}
} // namespace

int main()
{
    testAlphaKey();
    testMaskIntersection();
    testPremultipliedTransfer();
    testScaledViewport();
    testKeyedZoom();
    testKeyedQuarterTurn();
    testBlur();
    return ege_test::finish("api.blit");
}
