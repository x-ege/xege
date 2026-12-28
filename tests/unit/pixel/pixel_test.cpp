#include "test_support.h"

#include <algorithm>
#include <climits>
#include <initializer_list>
#include <string>

namespace
{

const ege::color_t background = EGERGB(7, 11, 19);
const ege::color_t red        = EGERGB(240, 16, 32);
const ege::color_t blue       = EGERGB(32, 16, 240);

void testViewport(bool clip)
{
    ege_test::Image single(8, 8);
    ege_test::Image batch(8, 8);
    if (!EGE_CHECK(single.value && batch.value)) {
        return;
    }

    for (ege::PIMAGE image : {single.value, batch.value}) {
        if (!EGE_CHECK_EQ(ege::getwidth(image), 8) || !EGE_CHECK_EQ(ege::getheight(image), 8)) {
            return;
        }
        ege::setbkcolor(background, image);
        ege::cleardevice(image);
        ege::setviewport(2, 2, 6, 6, 1, image);
        if (!clip) {
            ege::setviewport(2, 2, 6, 6, 0, image);
        }
        ege_test::checkViewport("setviewport", image, 2, 2, 6, 6, clip);
    }

    const int points[] = {
        0, 0, static_cast<int>(red), 3, 3, static_cast<int>(blue), -1, 0, 1, 0, -1, 2, 4, 0, 3, 0, 4, 4};
    for (int i = 0; i < 6; ++i) {
        const int* p = points + 3 * i;
        ege::putpixel(p[0], p[1], static_cast<ege::color_t>(p[2]), single.value);
    }
    ege::putpixels(6, points, batch.value);

    ege::color_t expected[8][8];
    for (auto& row : expected) {
        std::fill_n(row, 8, background);
    }
    expected[2][2] = red;
    expected[5][5] = blue;
    if (!clip) {
        expected[2][1] = 1;
        expected[1][2] = 2;
        expected[2][6] = 3;
        expected[6][2] = 4;
    }
    ege_test::checkPixels("putpixel", single.value, expected);
    ege_test::checkPixels("putpixels", batch.value, expected);
    EGE_CHECK_EQ(ege::getpixel(0, 0, single.value), red);
    EGE_CHECK_EQ(ege::getpixel(3, 3, batch.value), blue);
    if (clip) {
        ege_test::saveComparison("pixel", single.value, 8, 8, [&](int x, int y) { return expected[y][x]; });
    }

    for (ege::PIMAGE image : {single.value, batch.value}) {
        ege::setviewport(0, 0, 8, 8, 1, image);
        ege_test::checkViewport("reset", image, 0, 0, 8, 8, 1);
        ege::cleardevice(image);
    }
    const int corners[] = {0, 0, static_cast<int>(blue), 7, 7, static_cast<int>(red)};
    ege::putpixel(0, 0, blue, single.value);
    ege::putpixel(7, 7, red, single.value);
    ege::putpixels(2, corners, batch.value);
    for (auto& row : expected) {
        std::fill_n(row, 8, background);
    }
    expected[0][0] = blue;
    expected[7][7] = red;
    ege_test::checkPixels("putpixel after viewport reset", single.value, expected);
    ege_test::checkPixels("putpixels after viewport reset", batch.value, expected);
}

void testLogicalLimits(bool clip)
{
    ege_test::Image single(9, 7), batch(9, 7);
    ege::color_t    expected[7][9];
    for (auto& row : expected) {
        std::fill_n(row, 9, background);
    }
    for (ege::PIMAGE image : {single.value, batch.value}) {
        if (!ege_test::writePixels(image, expected)) {
            return;
        }
        ege::setviewport(2, 1, 7, 5, clip, image);
    }
    const int points[] = {-2, -1, 11, 0, 0, 22, 4, 3, 33, 6, 5, 44, -1, 1, 55, 2, -1, 66, 5, 2, 77, 2, 4, 88, -3, 0,
        101, 7, 0, 102, 0, -2, 103, 0, 6, 104, INT_MIN, 0, 105, INT_MAX, 0, 106, 0, INT_MIN, 107, 0, INT_MAX, 108, 0, 0,
        99};
    const int count    = static_cast<int>(sizeof points / (3 * sizeof points[0]));
    for (int i = 0; i < count; ++i) {
        const int* point = points + 3 * i;
        ege::putpixel(point[0], point[1], static_cast<ege::color_t>(point[2]), single.value);
    }
    ege::putpixels(count, points, batch.value);
    expected[1][2] = 99;
    expected[4][6] = 33;
    if (!clip) {
        expected[0][0] = 11;
        expected[6][8] = 44;
        expected[2][1] = 55;
        expected[0][4] = 66;
        expected[3][7] = 77;
        expected[5][4] = 88;
    }
    ege_test::checkPixels("logical single bounds and last duplicate", single.value, expected);
    ege_test::checkPixels("logical batch bounds and last duplicate", batch.value, expected);
}

void testViewportsOutsideCanvas(bool clip)
{
    const struct
    {
        const char* name;
        int         viewport[4];
        int         points[18];
        // Hand-calculated offsets in the 5x4 physical buffer for points 0..3.
        // Points 0..1 are inside the viewport; points 2..3 require clipping off.
        // A negative offset means the physical point is outside the canvas.
        int physicalIndices[4];
    } samples[] = {
        {"left-crossing", {-2, 1, 3, 3}, {2, 0, 11, 4, 1, 22, 5, 0, 33, 2, -1, 44, 1, 1, 55, 7, 1, 66}, {5, 12, 8, 0}},
        {"top-crossing", {1, -2, 4, 2}, {0, 2, 11, 2, 3, 22, -1, 2, 33, 1, 4, 44, 1, 1, 55, 1, 6, 66}, {1, 8, 0, 12}},
        {"right-crossing", {3, 1, 7, 3}, {0, 0, 11, 1, 1, 22, -1, 0, 33, 0, 2, 44, 2, 0, 55, -4, 1, 66},
            {8, 14, 7, 18}},
        {"bottom-crossing", {1, 2, 4, 6}, {0, 0, 11, 2, 1, 22, 3, 0, 33, 0, -1, 44, 1, 2, 55, 1, -3, 66},
            {11, 18, 14, 6}},
        {"disjoint", {6, 1, 8, 3}, {0, 0, 11, 1, 1, 22, -6, -1, 33, -2, 2, 44, -7, 0, 55, 0, 3, 66}, {-1, -1, 0, 19}},
    };

    const ege::color_t colors[] = {11U, 22U, 33U, 44U};
    for (const auto& sample : samples) {
        const std::string label = std::string(sample.name) + (clip ? " clipped" : " unclipped");
        ege::color_t      expected[4][5];
        for (auto& row : expected) {
            std::fill_n(row, 5, background);
        }
        ege_test::Image single(5, 4), batch(5, 4);
        for (ege::PIMAGE image : {single.value, batch.value}) {
            if (!ege_test::writePixels(image, expected)) {
                return;
            }
            ege::setviewport(
                sample.viewport[0], sample.viewport[1], sample.viewport[2], sample.viewport[3], clip, image);
            ege_test::checkViewport(label.c_str(), image, sample.viewport[0], sample.viewport[1], sample.viewport[2],
                sample.viewport[3], clip);
        }
        const int count = static_cast<int>(sizeof sample.points / (3 * sizeof sample.points[0]));
        for (int i = 0; i < count; ++i) {
            const int* point = sample.points + 3 * i;
            ege::putpixel(point[0], point[1], static_cast<ege::color_t>(point[2]), single.value);
        }
        ege::putpixels(count, sample.points, batch.value);
        for (int i = 0; i < (clip ? 2 : 4); ++i) {
            const int index = sample.physicalIndices[i];
            if (index >= 0) {
                expected[index / 5][index % 5] = colors[i];
            }
        }
        ege_test::checkPixels((label + " putpixel").c_str(), single.value, expected);
        ege_test::checkPixels((label + " putpixels").c_str(), batch.value, expected);
    }
}

void testEmptyLogicalBatches(bool clip)
{
    const ege::color_t original[4][5] = {
        {1U, 2U, 3U, 4U, 5U}, {6U, 7U, 8U, 9U, 10U}, {11U, 12U, 13U, 14U, 15U}, {16U, 17U, 18U, 19U, 20U}};
    ege_test::Image image(5, 4);
    if (!ege_test::writePixels(image.value, original)) {
        return;
    }
    ege::setviewport(-1, 1, 4, 3, clip, image.value);
    ege_test::checkViewport("empty batches viewport", image.value, -1, 1, 4, 3, clip);
    const int valid[]   = {1, 0, static_cast<int>(red), 2, 1, static_cast<int>(blue)};
    const int outside[] = {0, 0, 101, 6, 0, 102, 1, -2, 103, 1, 3, 104};

    const struct
    {
        const char* name;
        int         count;
        const int*  points;
    } samples[] = {{"empty batch", 0, nullptr}, {"zero count", 0, valid}, {"negative count", -1, valid},
        {"minimum count", INT_MIN, valid}, {"all points map outside canvas", 4, outside}};

    for (const auto& sample : samples) {
        ege::putpixels(sample.count, sample.points, image.value);
        const std::string label = std::string(sample.name) + (clip ? " clipped" : " unclipped");
        ege_test::checkPixels(label.c_str(), image.value, original);
    }
}

void testBufferAndPhysicalCoordinates()
{
    ege_test::Image image(7, 5);
    if (!EGE_CHECK(image.value != nullptr) || !EGE_CHECK_EQ(ege::getwidth(image.value), 7) ||
        !EGE_CHECK_EQ(ege::getheight(image.value), 5))
    {
        return;
    }
    ege::color_t* pixels = ege::getbuffer(image.value);
    if (!EGE_CHECK(pixels != nullptr)) {
        return;
    }
    pixels[0]         = red;
    pixels[4 * 7 + 6] = blue;
    EGE_CHECK_EQ(ege::getpixel(0, 0, image.value), red);
    EGE_CHECK_EQ(ege::getpixel(6, 4, image.value), blue);
    ege::putpixel(6, 0, blue, image.value);
    ege::putpixel(0, 4, red, image.value);
    EGE_CHECK_EQ(pixels[6], blue);
    EGE_CHECK_EQ(pixels[4 * 7], red);

    ege::setviewport(2, 1, 5, 4, 1, image.value);
    ege::putpixel(1, 2, blue, image.value);
    EGE_CHECK_EQ(pixels[3 * 7 + 3], blue);
    pixels[3 * 7 + 3] = red;
    EGE_CHECK_EQ(ege::getpixel(1, 2, image.value), red);
    EGE_CHECK_EQ(ege::getpixel_f(3, 3, image.value), red);
    ege::putpixel_f(0, 0, blue, image.value);
    EGE_CHECK_EQ(pixels[0], blue);
    const int physical[] = {0, 4, 11, 6, 0, 12};
    ege::putpixels_f(2, physical, image.value);
    EGE_CHECK_EQ(pixels[4 * 7], 11U);
    EGE_CHECK_EQ(pixels[6], 12U);
}

} // namespace

int main()
{
    testBufferAndPhysicalCoordinates();
    testViewport(true);
    testViewport(false);
    testLogicalLimits(true);
    testLogicalLimits(false);
    testViewportsOutsideCanvas(true);
    testViewportsOutsideCanvas(false);
    testEmptyLogicalBatches(true);
    testEmptyLogicalBatches(false);
    return ege_test::finish("api.pixel");
}
