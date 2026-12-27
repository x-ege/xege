#include "test_support.h"

#include <algorithm>
#include <climits>
#include <cstdlib>

namespace
{
using namespace ege;
using ege_test::checkPixels;
using ege_test::Image;
using ege_test::writePixels;
const color_t red   = EGERGB(255, 0, 0);
const color_t green = EGERGB(0, 255, 0);
const color_t blue  = EGERGB(0, 0, 255);

template <size_t H, size_t W> void paint(color_t (&pixels)[H][W], color_t color)
{
    for (auto& row : pixels) {
        std::fill_n(row, W, color);
    }
}

void testClippedCopy()
{
    Image   source(6, 5), target(8, 7);
    color_t src[5][6], expected[7][8];
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 6; ++x) {
            src[y][x] = (x + y) % 4 == 0 ? green : EGERGB(30 + x, 10 + y, 200);
        }
    }
    if (!writePixels(source.value, src) || !EGE_CHECK(target.value != nullptr)) {
        return;
    }
    setviewport(2, 1, 6, 6, 1, target.value);
    // Source and destination clipping must shift the two rectangles together.
    for (bool keyed : {true, false}) {
        paint(expected, blue);
        if (!writePixels(target.value, expected)) {
            return;
        }
        if (keyed) {
            EGE_CHECK_EQ(putimage_transparent(target.value, source.value, -2, 0, green, 0, -1, 9, 9), grOk);
        } else {
            EGE_CHECK_EQ(
                putimage_alphablend(target.value, source.value, -2, 0, 255, 0, -1, 9, 9, COLORTYPE_RGB32), grOk);
        }
        for (int y = 2; y < 6; ++y) {
            for (int x = 2; x < 6; ++x) {
                const auto c = src[y - 2][x];
                if (!keyed || c != green) {
                    expected[y][x] = c;
                }
            }
        }
        checkPixels("source top with destination left and bottom crop", target.value, expected);
    }
    EGE_CHECK_EQ(putimage_transparent(target.value, source.value, INT_MIN, 0, green), grOk);
    EGE_CHECK_EQ(putimage_transparent(target.value, source.value, 0, 0, green, 6, 0, 0, 0), grOk);
    EGE_CHECK_EQ(putimage_alphablend(target.value, source.value, 0, 0, 255, 0, 5, 0, 0, COLORTYPE_RGB32), grOk);
    EGE_CHECK_EQ(putimage_alphafilter(target.value, source.value, 0, 0, source.value, 0, 5, 1, 1), grOk);
    setviewport(9, 1, 10, 6, 1, target.value);
    EGE_CHECK_EQ(putimage_transparent(target.value, source.value, 0, 0, green), grOk);
    setviewport(2, 8, 6, 9, 1, target.value);
    EGE_CHECK_EQ(putimage_alphablend(target.value, source.value, 0, 0, 255, 0, 0, 6, 5, COLORTYPE_RGB32), grOk);
    checkPixels("empty source or destination intersection", target.value, expected);
    checkPixels("clipping preserves source", source.value, src);
}

void testScaledAlpha()
{
    Image   source(12, 12), target(16, 16);
    color_t src[12][12], before[16][16];
    paint(src, red);
    paint(before, blue);
    if (!writePixels(source.value, src) || !EGE_CHECK(target.value != nullptr)) {
        return;
    }
    ege_transform_translate(3, 5, target.value);
    for (bool smooth : {false, true}) {
        for (auto format : {COLORTYPE_PRGB32, COLORTYPE_ARGB32, COLORTYPE_RGB32}) {
            if (!writePixels(target.value, before)) {
                return;
            }
            EGE_CHECK_EQ(
                putimage_alphablend(target.value, source.value, 2, 2, 0, 0, 128, 0, 0, 0, 0, smooth, format), grOk);
            GdiFlush();
            const auto* p = ege_test::checkedBuffer("scaled alpha", target.value, 16, 16);
            if (!p) {
                return;
            }
            // Interior samples avoid the bicubic edge footprint.
            for (int y = 0; y < 16; ++y) {
                for (int x = 0; x < 16; ++x) {
                    const auto c = p[y * 16 + x];
                    if (x < 2 || x >= 14 || y < 2 || y >= 14) {
                        EGE_CHECK_EQ(c, blue);
                    } else if (x >= 5 && x < 11 && y >= 5 && y < 11) {
                        EGE_CHECK(std::abs(int(EGEGET_R(c)) - 128) <= 1 && EGEGET_G(c) == 0 &&
                            std::abs(int(EGEGET_B(c)) - 127) <= 1);
                    }
                }
            }
            const auto origin = ege_transform_calc(0, 0, target.value);
            EGE_CHECK_EQ(origin.x, 3);
            EGE_CHECK_EQ(origin.y, 5);
        }
    }
    ege_transform_reset(target.value);
    setviewport(3, 3, 9, 9, 0, target.value);
    if (!writePixels(target.value, before)) {
        return;
    }
    EGE_CHECK_EQ(putimage_withalpha(target.value, source.value, -2, -2, 0, 0, 0, 0, 0, 0, false), grOk);
    for (int y = 1; y < 13; ++y) {
        std::fill_n(before[y] + 1, 12, red);
    }
    checkPixels("unclipped viewport with default extents", target.value, before);
    checkPixels("smooth transfer source", source.value, src);
}

void testBlurIntersection()
{
    Image   clipped(10, 9), reference(10, 9);
    color_t src[9][10];
    for (int y = 0; y < 9; ++y) {
        for (int x = 0; x < 10; ++x) {
            src[y][x] = EGERGB(13 * x, 10 * y, 7 * (x + y));
        }
    }

    const struct
    {
        int x, y, w, h, left, top, width, height;
    } cases[] = {{-2, -3, 6, 6, 0, 0, 4, 3}, {7, 6, 8, 9, 7, 6, 3, 3}, {2, 3, 0, 0, 2, 3, 8, 6},
        {-1, -1, 0, 0, 0, 0, 10, 9}, {6, 5, INT_MAX, INT_MAX, 6, 5, 4, 4}};

    for (int intensity : {64, 192}) {
        for (const auto& r : cases) {
            if (!writePixels(clipped.value, src) || !writePixels(reference.value, src)) {
                return;
            }
            EGE_CHECK_EQ(imagefilter_blurring(clipped.value, intensity, 255, r.x, r.y, r.w, r.h), grOk);
            EGE_CHECK_EQ(imagefilter_blurring(reference.value, intensity, 255, r.left, r.top, r.width, r.height), grOk);
            color_t expected[9][10];
            std::memcpy(expected, src, sizeof src);
            const auto* p = getbuffer(reference.value);
            for (int y = r.top; y < r.top + r.height; ++y) {
                std::copy_n(p + y * 10 + r.left, r.width, expected[y] + r.left);
            }
            EGE_CHECK((expected[r.top][r.left] & 0xffffffU) != (src[r.top][r.left] & 0xffffffU));
            checkPixels("blur clipped to original intersection", clipped.value, expected);
        }
        if (!writePixels(clipped.value, src)) {
            return;
        }
        EGE_CHECK_EQ(imagefilter_blurring(clipped.value, intensity, 255, -6, -6, 3, 3), grInvalidRegion);
        EGE_CHECK_EQ(imagefilter_blurring(clipped.value, intensity, 255, 2, -3, 2, 3), grInvalidRegion);
        EGE_CHECK_EQ(imagefilter_blurring(clipped.value, intensity, 255, INT_MIN, 0, INT_MAX, 4), grInvalidRegion);
        checkPixels("empty blur intersection", clipped.value, src);
    }
}

void testWideBlur()
{
    constexpr int width = 8194, height = 3;
    Image         wide(width, height), sample(2, height);
    if (!ege_test::checkedBuffer("wide blur", wide.value, width, height) ||
        !ege_test::checkedBuffer("reference blur", sample.value, 2, height))
    {
        return;
    }
    auto* pixels = getbuffer(wide.value);
    auto* ref    = getbuffer(sample.value);
    for (int intensity : {64, 192}) {
        // The row is periodic. A two-column crop at the right must give the same
        // result as the same two columns at the origin, without touching the left.
        for (int y = 0; y < height; ++y) {
            ref[2 * y]     = EGERGB(40, y * 60, 210);
            ref[2 * y + 1] = EGERGB(180, 90, y * 30);
            for (int x = 0; x < width; ++x) {
                pixels[y * width + x] = ref[2 * y + x % 2];
            }
        }
        EGE_CHECK_EQ(imagefilter_blurring(sample.value, intensity, 255), grOk);
        EGE_CHECK_EQ(imagefilter_blurring(wide.value, intensity, 255, width - 2, 0, 2, height), grOk);
        for (int y = 0; y < height; ++y) {
            const auto* row = pixels + y * width;
            EGE_CHECK_EQ(row[width - 3], EGERGB(180, 90, y * 30));
            EGE_CHECK(std::equal(row + width - 2, row + width, ref + y * 2));
        }

        // A uniform full-width image should agree with a small image at both edges.
        Image compact(5, height);
        if (!ege_test::checkedBuffer("small blur", compact.value, 5, height)) {
            return;
        }
        auto* baseline = getbuffer(compact.value);
        std::fill_n(pixels, width * height, red);
        std::fill_n(baseline, 5 * height, red);
        EGE_CHECK_EQ(imagefilter_blurring(wide.value, intensity, 255), grOk);
        EGE_CHECK_EQ(imagefilter_blurring(compact.value, intensity, 255), grOk);
        for (int y = 0; y < height; ++y) {
            const auto* row = pixels + y * width;
            EGE_CHECK_EQ(row[0], baseline[y * 5]);
            EGE_CHECK_EQ(row[width - 2], baseline[y * 5 + 3]);
            EGE_CHECK_EQ(row[width - 1], baseline[y * 5 + 4]);
            EGE_CHECK(row[width - 1] != red);
        }
    }
}

void testThinBlur()
{
    Image target(9, 9);
    for (int intensity : {64, 192}) {
        for (bool vertical : {true, false}) {
            color_t expected[9][9];
            paint(expected, green);
            const int dx = vertical ? 0 : 1, dy = vertical ? 1 : 0;
            for (int i = -2; i <= 2; ++i) {
                expected[4 + i * dy][4 + i * dx] = i == 0 ? EGERGB(240, 0, 0) : EGERGB(0, 0, 0);
            }
            if (!writePixels(target.value, expected)) {
                return;
            }
            EGE_CHECK_EQ(
                imagefilter_blurring(target.value, intensity, 256, 4 - 2 * dx, 4 - 2 * dy, 1 + 4 * dx, 1 + 4 * dy),
                grOk);
            // Half of the impulse remains at the center, one quarter reaches each neighbour.
            expected[4][4]           = EGERGB(120, 0, 0);
            expected[4 + dy][4 + dx] = expected[4 - dy][4 - dx] = EGERGB(60, 0, 0);
            checkPixels("one-dimensional blur respects guards", target.value, expected);
            EGE_CHECK_EQ(imagefilter_blurring(target.value, intensity, 256, 4, 4, 1, 1), grOk);
            checkPixels("single pixel has no neighbours", target.value, expected);
        }
    }
}
} // namespace

int main()
{
    testClippedCopy();
    testScaledAlpha();
    testBlurIntersection();
    testThinBlur();
    testWideBlur();
    return ege_test::finish("api.composite_edges");
}
