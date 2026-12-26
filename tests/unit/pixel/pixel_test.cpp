#include "test_support.h"

int main()
{
    ege_test::Image image(8, 8);
    if (!EGE_CHECK(image.value != nullptr)) {
        return ege_test::finish("api.pixel");
    }

    const ege::color_t background = EGERGB(7, 11, 19);
    const ege::color_t red = EGERGB(240, 16, 32);
    const ege::color_t blue = EGERGB(32, 16, 240);
    ege::setbkcolor(background, image.value);
    ege::cleardevice(image.value);
    ege::setviewport(2, 2, 6, 6, 1, image.value);

    const int points[] = {
        0, 0, static_cast<int>(red),
        3, 3, static_cast<int>(blue),
        -1, 0, 1,
        0, -1, 2,
        4, 0, 3,
        0, 4, 4
    };
    ege::putpixels(6, points, image.value);
    ege::color_t expected[8][8];
    for (auto& row : expected) {
        for (auto& pixel : row) {
            pixel = background;
        }
    }
    expected[2][2] = red;
    expected[5][5] = blue;
    ege_test::checkPixels("putpixels viewport=(2,2,6,6) clip=1", image.value, expected);

    ege::putpixel(1, 2, blue, image.value);
    expected[4][3] = blue;
    ege_test::checkPixels("putpixel(1,2) viewport=(2,2,6,6) clip=1", image.value, expected);
    ege::color_t* pixels = ege::getbuffer(image.value);
    if (EGE_CHECK(pixels != nullptr)) {
        pixels[4 * 8 + 3] = red;
        EGE_CHECK_EQ(ege::getpixel(1, 2, image.value), red);
    }
    return ege_test::finish("api.pixel");
}
