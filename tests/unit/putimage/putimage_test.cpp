#include "test_support.h"

#include <algorithm>
#include <cstring>

namespace {

const ege::color_t background = EGERGB(7, 11, 19);

template <std::size_t Height, std::size_t Width>
bool writePixels(ege::PIMAGE image, const ege::color_t (&pixels)[Height][Width])
{
    if (!EGE_CHECK(image != nullptr) ||
        !EGE_CHECK_EQ(ege::getwidth(image), static_cast<int>(Width)) ||
        !EGE_CHECK_EQ(ege::getheight(image), static_cast<int>(Height))) {
        return false;
    }
    ege::color_t* buffer = ege::getbuffer(image);
    if (!EGE_CHECK(buffer != nullptr)) {
        return false;
    }
    std::memcpy(buffer, pixels, sizeof pixels);
    return true;
}

void testCopyAndClipping()
{
    const ege::color_t pixels[3][4] = {
        {EGERGB(255, 0, 0), EGERGB(31, 47, 63), EGERGB(71, 83, 97), EGERGB(0, 255, 0)},
        {EGERGB(103, 109, 127), EGERGB(255, 255, 255), EGERGB(131, 149, 157), EGERGB(163, 173, 181)},
        {EGERGB(0, 0, 255), EGERGB(191, 199, 211), EGERGB(223, 227, 239), EGERGB(255, 255, 0)}
    };
    ege_test::Image source(4, 3);
    ege_test::Image target(8, 6);
    if (!writePixels(source.value, pixels)) {
        return;
    }
    const struct {
        const char* name;
        int x, y, sourceX, sourceY, width, height;
    } cases[] = {
        {"whole (2,1)", 2, 1, 0, 0, 4, 3},
        {"bottom-right 2x2", 2, 1, 2, 1, 2, 2},
        {"negative (-1,1)", -1, 1, 0, 0, 4, 3},
        {"no intersection (8,0)", 8, 0, 0, 0, 4, 3}
    };
    for (const auto& sample : cases) {
        ege::color_t expected[6][8];
        for (auto& row : expected) {
            std::fill(row, row + 8, background);
        }
        if (!writePixels(target.value, expected)) {
            return;
        }
        if (sample.sourceX == 0 && sample.sourceY == 0) {
            ege::putimage(target.value, sample.x, sample.y, source.value, SRCCOPY);
        } else {
            ege::putimage(target.value, sample.x, sample.y, sample.width, sample.height,
                          source.value, sample.sourceX, sample.sourceY, SRCCOPY);
        }
        for (int y = 0; y < sample.height; ++y) {
            for (int x = 0; x < sample.width; ++x) {
                const int dx = sample.x + x, dy = sample.y + y;
                if (dx >= 0 && dx < 8 && dy >= 0 && dy < 6) {
                    expected[dy][dx] = pixels[sample.sourceY + y][sample.sourceX + x];
                }
            }
        }
        ege_test::checkPixels(sample.name, target.value, expected);
        ege_test::checkPixels(sample.name, source.value, pixels);
    }
}

void makeMarkers(ege::color_t (&pixels)[16][16])
{
    const ege::color_t quadrants[2][2] = {
        {EGERGB(255, 0, 0), EGERGB(0, 255, 0)},
        {EGERGB(0, 0, 255), EGERGB(255, 255, 0)}
    };
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            pixels[y][x] = quadrants[y / 8][x / 8];
            if (x >= 6 && x <= 10 && y >= 6 && y <= 10) {
                pixels[y][x] = EGERGB(255, 255, 255);
            }
            if (x >= 12 && x <= 14 && y >= 7 && y <= 9) {
                pixels[y][x] = EGERGB(255, 0, 255);
            }
        }
    }
}

void testStretch()
{
    ege::color_t pixels[16][16];
    makeMarkers(pixels);
    ege_test::Image source(16, 16);
    ege_test::Image target(40, 40);
    if (!writePixels(source.value, pixels)) {
        return;
    }
    for (int zoom = 1; zoom <= 2; ++zoom) {
        ege::color_t expected[40][40];
        for (auto& row : expected) {
            std::fill(row, row + 40, background);
        }
        if (!writePixels(target.value, expected)) {
            return;
        }
        ege::putimage(target.value, 4, 4, 16 * zoom, 16 * zoom,
                      source.value, 0, 0, 16, 16, SRCCOPY);
        for (int y = 0; y < 16 * zoom; ++y) {
            for (int x = 0; x < 16 * zoom; ++x) {
                expected[y + 4][x + 4] = pixels[y / zoom][x / zoom];
            }
        }
        ege_test::checkPixels(zoom == 1 ? "stretch 1x" : "stretch 2x", target.value, expected);
        ege_test::checkPixels("stretch source", source.value, pixels);
    }
}

} // namespace

int main()
{
    testCopyAndClipping();
    testStretch();
    return ege_test::finish("api.putimage");
}
