#include "test_support.h"
#include "copy_sample.h"

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <string>

namespace
{
using namespace ege;
using ege_test::checkPixels;
using ege_test::copyPixels;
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

void testTransferClipFlag()
{
    Image   source(4, 3), mask(4, 3), target(6, 5);
    color_t opaque[3][4], expected[5][6];
    paint(opaque, 255);
    if (!writePixels(source.value, copyPixels) || !writePixels(mask.value, opaque) ||
        !EGE_CHECK(target.value != nullptr))
    {
        return;
    }
    const color_t bg       = EGERGB(18, 35, 44);
    PIMAGE        previous = gettarget();
    EGE_CHECK_EQ(settarget(target.value), grOk);
    for (int clip : {1, 0}) {
        setviewport(2, 2, 4, 3, clip);
        // Exercise all four viewport edges, then the physical edges of the bitmap.
        for (const auto origin : {POINT{-1, -1}, POINT{-3, -3}, POINT{2, 1}}) {
            const int dx = origin.x, dy = origin.y;
            auto      draw = [&](const char* name, auto operation) {
                paint(expected, bg);
                if (!writePixels(target.value, expected)) {
                    return;
                }
                EGE_CHECK_EQ(operation(), grOk);
                GdiFlush();
                for (int y = 0; y < 5; ++y) {
                    for (int x = 0; x < 6; ++x) {
                        const int sx = x - 2 - dx, sy = y - 2 - dy;
                        if (clip && !(y == 2 && (x == 2 || x == 3))) {
                            continue;
                        }
                        if (sx >= 0 && sx < 4 && sy >= 0 && sy < 3) {
                            expected[y][x] = copyPixels[sy][sx];
                        }
                    }
                }
                checkPixels(name, target.value, expected);
                EGE_CHECK(gettarget() == target.value);
            };
            draw("keyed", [&] { return putimage_transparent(nullptr, source.value, dx, dy, bg); });
            draw("alpha keyed", [&] { return putimage_alphatransparent(nullptr, source.value, dx, dy, bg, 255); });
            draw("mask", [&] { return putimage_alphafilter(nullptr, source.value, dx, dy, mask.value, 0, 0, 4, 3); });
            draw("RGB blend", [&] { return putimage_alphablend(nullptr, source.value, dx, dy, 255, COLORTYPE_RGB32); });
            draw("ARGB blend",
                [&] { return putimage_alphablend(nullptr, source.value, dx, dy, 255, 0, 0, COLORTYPE_ARGB32); });
            draw("PRGB blend",
                [&] { return putimage_alphablend(nullptr, source.value, dx, dy, 255, COLORTYPE_PRGB32); });
            draw("premultiplied", [&] { return putimage_withalpha(nullptr, source.value, dx, dy); });
            draw("scaled blend", [&] {
                return putimage_alphablend(
                    nullptr, source.value, dx, dy, 4, 3, 255, 0, 0, 4, 3, false, COLORTYPE_ARGB32);
            });
            draw("scaled premultiplied",
                [&] { return putimage_withalpha(nullptr, source.value, dx, dy, 4, 3, 0, 0, 4, 3, false); });
        }
        ege_test::checkViewport("after transfers", target.value, 2, 2, 4, 3, clip);
    }
    EGE_CHECK_EQ(settarget(previous), grOk);
    checkPixels("source after current-target transfers", source.value, copyPixels);
    checkPixels("mask after current-target transfers", mask.value, opaque);
}

void testScaledSourceTail()
{
    Image source(4, 3), target(6, 6);
    if (!writePixels(source.value, copyPixels)) {
        return;
    }

    // Both origins select physical (2,1). A nonpositive extent takes the remainder
    // on its axis, while an explicit width or height still selects the requested strip.
    const struct
    {
        int origin, width, height, destWidth, destHeight;
    } cases[] = {{0, 2, 2, 4, 4}, {0, 0, 0, 4, 4}, {0, -1, -1, 4, 4}, {1, 2, 2, 4, 4}, {1, 0, 0, 4, 4}, {1, 1, 0, 2, 4},
        {1, 0, 1, 4, 2}};

    color_t expected[6][6], background[6][6];
    paint(background, blue);
    for (const auto& c : cases) {
        setviewport(c.origin, c.origin, 4, 3, 1, source.value);
        const int sx = 2 - c.origin, sy = 1 - c.origin;
        paint(expected, blue);
        for (int y = 0; y < c.destHeight; ++y) {
            for (int x = 0; x < c.destWidth; ++x) {
                expected[y + 1][x + 1] = copyPixels[1 + y / 2][2 + x / 2];
            }
        }
        const auto details = " origin=" + std::to_string(c.origin) + " src extent=" + std::to_string(c.width) + "x" +
            std::to_string(c.height);
        for (auto fmt : {COLORTYPE_RGB32, COLORTYPE_ARGB32, COLORTYPE_PRGB32}) {
            if (!writePixels(target.value, background)) {
                return;
            }
            EGE_CHECK_EQ(putimage_alphablend(target.value, source.value, 1, 1, c.destWidth, c.destHeight, 255, sx, sy,
                             c.width, c.height, false, fmt),
                grOk);
            GdiFlush();
            const auto label = "scaled blend" + details + " format=" + std::to_string(fmt);
            checkPixels(label.c_str(), target.value, expected);
        }
        if (!writePixels(target.value, background)) {
            return;
        }
        EGE_CHECK_EQ(putimage_withalpha(
                         target.value, source.value, 1, 1, c.destWidth, c.destHeight, sx, sy, c.width, c.height, false),
            grOk);
        GdiFlush();
        const auto label = "scaled withalpha" + details;
        checkPixels(label.c_str(), target.value, expected);
    }
    // A default destination size follows the resolved source size. An empty tail paints nothing.
    setviewport(1, 1, 4, 3, 1, source.value);
    for (const auto origin : {POINT{1, 0}, POINT{3, 0}, POINT{1, 2}}) {
        paint(expected, blue);
        if (origin.x == 1 && origin.y == 0) {
            for (int y = 0; y < 2; ++y) {
                std::copy_n(copyPixels[1 + y] + 2, 2, expected[1 + y] + 1);
            }
        }
        if (!writePixels(target.value, background)) {
            return;
        }
        EGE_CHECK_EQ(putimage_alphablend(target.value, source.value, 1, 1, 0, 0, 255, origin.x, origin.y, 0, 0, false,
                         COLORTYPE_ARGB32),
            grOk);
        GdiFlush();
        checkPixels("default blend destination", target.value, expected);
        if (!writePixels(target.value, background)) {
            return;
        }
        EGE_CHECK_EQ(putimage_withalpha(target.value, source.value, 1, 1, 0, 0, origin.x, origin.y, 0, 0, false), grOk);
        GdiFlush();
        checkPixels("default withalpha destination", target.value, expected);
    }
    checkPixels("scaled source tail", source.value, copyPixels);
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
    testTransferClipFlag();
    testScaledSourceTail();
    testScaledAlpha();
    testBlurIntersection();
    testThinBlur();
    testWideBlur();
    return ege_test::finish("api.composite_edges");
}
