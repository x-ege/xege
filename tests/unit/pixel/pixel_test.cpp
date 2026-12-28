#include "test_support.h"

#include <algorithm>
#include <climits>
#include <initializer_list>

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
    return ege_test::finish("api.pixel");
}
