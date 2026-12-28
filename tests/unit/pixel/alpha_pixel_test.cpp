#include "test_support.h"

#include <algorithm>
#include <climits>

namespace
{

using ege::color_t;
const color_t blue = EGEARGB(85, 0, 0, 255);

// Red over blue makes each effective alpha directly observable in the red channel.
// The blue channel must be its complement. Only the source-over operations change A.
color_t overBlue(int alpha)
{
    return EGEARGB(85 + (170 * alpha + 127) / 255, alpha, 0, 255 - alpha);
}

void testWrites(bool clip)
{
    ege_test::Image canvas(9, 7);
    auto            image = canvas.value;
    color_t         expected[7][9];
    for (auto& row : expected) {
        std::fill_n(row, 9, blue);
    }
    if (!ege_test::writePixels(image, expected)) {
        return;
    }
    ege::setviewport(2, 1, 7, 5, clip, image);
    const int alphas[] = {0, 1, 128, 254, 255};
    for (int x = 0; x < 5; ++x) {
        const int     alpha = alphas[x];
        const color_t red   = EGEARGB(alpha, 255, 0, 0);
        ege::putpixel_savealpha(x, 0, red, image);
        ege::putpixel_withalpha(x, 1, red, image);
        ege::putpixel_alphablend(x, 2, red, image);
        ege::putpixel_alphablend(x, 3, red, 128, image);
        expected[1][x + 2] = EGEARGB(85, 255, 0, 0);
        expected[2][x + 2] = EGEARGB(85, alpha, 0, 255 - alpha);
        expected[3][x + 2] = overBlue(alpha);
        expected[4][x + 2] = overBlue((alpha * 128 + 127) / 255);

        // The fast overloads take physical coordinates. All accesses stay inside the image.
        ege::putpixel_savealpha_f(x, 0, red, image);
        ege::putpixel_withalpha_f(x, 5, red, image);
        ege::putpixel_alphablend_f(x, 6, red, image);
        ege::putpixel_alphablend_f(8, x, EGERGB(255, 0, 0), static_cast<unsigned char>(alpha), image);
        expected[0][x] = EGEARGB(85, 255, 0, 0);
        expected[5][x] = EGEARGB(85, alpha, 0, 255 - alpha);
        expected[6][x] = overBlue(alpha);
        expected[x][8] = overBlue(alpha);
    }
    ege_test::checkPixels("logical and physical alpha writes", image, expected);
    // These logical positions are outside the backing store regardless of the clip setting.
    ege::putpixel_savealpha(-3, 0, 0, image);
    ege::putpixel_withalpha(0, -2, EGERGB(0, 255, 0), image);
    ege::putpixel_alphablend(7, 0, EGERGB(0, 255, 0), image);
    ege::putpixel_alphablend(0, 6, EGERGB(0, 255, 0), 255, image);
    ege_test::checkPixels("outside the image", image, expected);
}

void testLogicalViewportEdges(bool clip)
{
    using Writer = void (*)(int, int, color_t, ege::PIMAGE);

    const struct
    {
        const char* name;
        Writer      write;
        color_t     painted;
    } writers[] = {{"savealpha viewport edges", ege::putpixel_savealpha, EGEARGB(85, 255, 0, 0)},
        {"withalpha viewport edges", ege::putpixel_withalpha, EGEARGB(85, 128, 0, 127)},
        {"alphablend viewport edges", static_cast<Writer>(ege::putpixel_alphablend), overBlue(128)},
        {"alphablend factor viewport edges",
            [](int x, int y, color_t color, ege::PIMAGE image) { ege::putpixel_alphablend(x, y, color, 128, image); },
            overBlue(64)}};

    const struct
    {
        int  logicalX, logicalY, physicalX, physicalY;
        bool inViewport;
    } points[] = {{0, 0, 2, 1, true}, {4, 3, 6, 4, true}, {-1, 1, 1, 2, false}, {1, -1, 3, 0, false},
        {5, 2, 7, 3, false}, {2, 4, 4, 5, false}, {-2, 5, 0, 6, false}, {6, -1, 8, 0, false}};

    const int outside[][2] = {{-3, 0}, {7, 0}, {0, -2}, {0, 6}, {INT_MIN, 0}, {INT_MAX, 0}, {0, INT_MIN}, {0, INT_MAX}};
    for (const auto& writer : writers) {
        ege_test::Image canvas(9, 7);
        auto            image = canvas.value;
        color_t         expected[7][9];
        for (auto& row : expected) {
            std::fill_n(row, 9, blue);
        }
        if (!ege_test::writePixels(image, expected)) {
            return;
        }
        ege::setviewport(2, 1, 7, 5, clip, image);
        for (const auto& point : points) {
            writer.write(point.logicalX, point.logicalY, EGEARGB(128, 255, 0, 0), image);
            if (!clip || point.inViewport) {
                expected[point.physicalY][point.physicalX] = writer.painted;
            }
        }
        for (const auto& point : outside) {
            writer.write(point[0], point[1], EGEARGB(128, 255, 0, 0), image);
        }
        ege_test::checkPixels(writer.name, image, expected);
    }
}

void testPhysicalLimits()
{
    ege_test::Image canvas(4, 3);
    auto            image = canvas.value;
    color_t         expected[3][4];
    for (auto& row : expected) {
        std::fill_n(row, 4, blue);
    }
    if (!ege_test::writePixels(image, expected)) {
        return;
    }
    const int outside[] = {
        INT_MIN, 0, 1, INT_MAX, 2, 2, 0, INT_MIN, 3, 3, INT_MAX, 4, -1, 1, 5, 4, 1, 6, 2, -1, 7, 2, 3, 8};
    ege::putpixels(8, outside, image);
    ege::putpixels_f(8, outside, image);
    ege::putpixels(1, nullptr, image);
    ege::putpixels_f(1, nullptr, image);
    const int points[] = {0, 0, 11, 2, 5, 22, 3, 2, 33, 0, 0, 44, -1, 1, 55};
    ege::putpixels(0, points, image);
    ege::putpixels_f(-1, points, image);
    for (int i = 0; i < 8; ++i) {
        const int x = outside[3 * i], y = outside[3 * i + 1];
        EGE_CHECK_EQ(ege::getpixel_f(x, y, image), 0U);
        ege::putpixel_f(x, y, 0, image);
        ege::putpixel_withalpha_f(x, y, 0xffffffffU, image);
        ege::putpixel_savealpha_f(x, y, 0, image);
        ege::putpixel_alphablend_f(x, y, 0xffffffffU, image);
        ege::putpixel_alphablend_f(x, y, 0xffffffffU, 128, image);
    }
    ege_test::checkPixels("invalid points preserve all channels", image, expected);
    ege::setviewport(1, 1, 3, 2, 1, image);
    ege::putpixels_f(5, points, image);
    expected[0][0] = 44;
    expected[2][3] = 33;
    ege_test::checkPixels("mixed physical batch, last duplicate wins", image, expected);
}

void testImageAlpha()
{
    ege_test::Image image(3, 2);
    color_t         expected[2][3] = {{0x00112233U, 0x7f445566U, 0xff778899U}, {0U, 0xffffffffU, 0x80010203U}};
    if (!ege_test::writePixels(image.value, expected)) {
        return;
    }
    for (int alpha : {-1, 0, 127, 255, 256}) {
        ege::ege_setalpha(alpha, image.value);
        const unsigned int a = static_cast<unsigned int>(std::clamp(alpha, 0, 255));
        for (auto& row : expected) {
            for (color_t& pixel : row) {
                pixel = (a << 24) | (pixel & 0x00ffffffU);
            }
        }
        ege_test::checkPixels("ege_setalpha preserves RGB", image.value, expected);
    }
}

} // namespace

int main()
{
    testWrites(false);
    testWrites(true);
    testLogicalViewportEdges(false);
    testLogicalViewportEdges(true);
    testPhysicalLimits();
    testImageAlpha();
    return ege_test::finish("api.alpha_pixel");
}
