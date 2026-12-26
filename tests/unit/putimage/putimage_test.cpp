#include "test_support.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

namespace {

const ege::color_t background = EGERGB(7, 11, 19);
const float halfPi = 1.5707963267948966f;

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

void testTransparentColor()
{
    const ege::color_t key = EGEARGB(173, 17, 34, 51);
    const ege::color_t pixels[3][4] = {
        {EGEARGB(0, 17, 34, 51), EGERGB(255, 0, 0), EGEARGB(128, 17, 34, 51), EGERGB(0, 255, 0)},
        {EGERGB(0, 0, 255), EGERGB(17, 34, 51), EGERGB(255, 255, 0), EGERGB(17, 34, 51)},
        {EGEARGB(128, 17, 34, 51), EGERGB(255, 0, 255), EGEARGB(0, 17, 34, 51), EGERGB(0, 255, 255)}
    };
    ege_test::Image source(4, 3);
    ege_test::Image target(8, 6);
    ege::color_t expected[6][8];
    for (int y = 0; y < 6; ++y) {
        for (int x = 0; x < 8; ++x) {
            expected[y][x] = EGERGB(7 + x, 11 + y, 19);
        }
    }
    if (!writePixels(source.value, pixels) || !writePixels(target.value, expected)) {
        return;
    }
    if (!EGE_CHECK_EQ(ege::putimage_transparent(target.value, source.value, 2, 1, key), ege::grOk)) {
        return;
    }
    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 4; ++x) {
            if ((x + y) % 2 == 1) {
                expected[y + 1][x + 2] = pixels[y][x];
            }
        }
    }
    ege_test::checkPixels("transparent hit/miss", target.value, expected);
    ege_test::checkPixels("transparent source", source.value, pixels);
}

template <std::size_t Height, std::size_t Width>
const ege::color_t* checkOutside(const char* sample, ege::PCIMAGE image,
                                 const ege::color_t (&before)[Height][Width],
                                 int left, int top, int lastX, int lastY)
{
    if (!EGE_CHECK(image != nullptr) ||
        !EGE_CHECK_EQ(ege::getwidth(image), static_cast<int>(Width)) ||
        !EGE_CHECK_EQ(ege::getheight(image), static_cast<int>(Height))) {
        return nullptr;
    }
    const ege::color_t* buffer = ege::getbuffer(image);
    if (!EGE_CHECK(buffer != nullptr)) {
        return nullptr;
    }
    int differences = 0;
    for (std::size_t y = 0; y < Height; ++y) {
        for (std::size_t x = 0; x < Width; ++x) {
            if (static_cast<int>(x) >= left && static_cast<int>(x) <= lastX &&
                static_cast<int>(y) >= top && static_cast<int>(y) <= lastY) {
                continue;
            }
            if (buffer[y * Width + x] == before[y][x]) {
                continue;
            }
            ++differences;
            if (differences == 1) {
                std::cerr << sample << " outside at (" << x << ',' << y << ") expected=0x"
                          << std::hex << before[y][x] << " actual=0x" << buffer[y * Width + x]
                          << std::dec << '\n';
            }
        }
    }
    EGE_CHECK_EQ(differences, 0);
    return buffer;
}

void testAlphaFormats()
{
    const struct { const char* name; ege::color_type type; ege::color_t red; } formats[] = {
        {"RGB32", ege::COLORTYPE_RGB32, 0x00ff0000U},
        {"ARGB32", ege::COLORTYPE_ARGB32, 0x80ff0000U},
        {"PRGB32", ege::COLORTYPE_PRGB32, 0x80800000U}
    };
    const struct { int factor, halfRed; } samples[] = {
        {0, 0}, {1, 1}, {127, 64}, {128, 64}, {254, 127}, {255, 128}
    };
    ege_test::Image source(2, 2);
    ege_test::Image target(6, 6);
    ege::color_t before[6][6];
    for (auto& row : before) {
        std::fill(row, row + 6, EGERGB(0, 0, 255));
    }
    for (const auto& format : formats) {
        const ege::color_t pixels[2][2] = {{format.red, format.red}, {format.red, format.red}};
        if (!writePixels(source.value, pixels)) {
            return;
        }
        for (const auto& sample : samples) {
            for (int scaled = 0; scaled <= 1; ++scaled) {
                if (!writePixels(target.value, before)) {
                    return;
                }
                const int position = scaled ? 1 : 2, width = scaled ? 4 : 2;
                const int result = scaled
                    ? ege::putimage_alphablend(target.value, source.value, position, position, width, width,
                                              static_cast<unsigned char>(sample.factor), 0, 0, 2, 2, false, format.type)
                    : ege::putimage_alphablend(target.value, source.value, position, position,
                                              static_cast<unsigned char>(sample.factor), format.type);
                ege_test::checkPixels("alpha source", source.value, pixels);
                if (!EGE_CHECK_EQ(result, ege::grOk)) {
                    continue;
                }
                if (sample.factor == 0) {
                    ege_test::checkPixels("alpha factor zero", target.value, before);
                    continue;
                }
                const ege::color_t* buffer = checkOutside(format.name, target.value, before,
                    position, position, position + width - 1, position + width - 1);
                if (!buffer) {
                    return;
                }
                const int red = format.type == ege::COLORTYPE_RGB32 ? sample.factor : sample.halfRed;
                const int expected[] = {red, 0, 255 - red};
                const unsigned int shifts[] = {16, 8, 0};
#ifdef _WIN32
                // System AlphaBlend and GDI+ may round a channel differently.
                const int tolerance = scaled || format.type == ege::COLORTYPE_PRGB32 ? 1 : 0;
#else
                const int tolerance = 0;
#endif
                for (int y = position; y < position + width; ++y) {
                    for (int x = position; x < position + width; ++x) {
                        for (int channel = 0; channel < 3; ++channel) {
                            const int actual = (buffer[y * 6 + x] >> shifts[channel]) & 255;
                            if (!EGE_CHECK(std::abs(actual - expected[channel]) <= tolerance)) {
                                std::cerr << format.name << " factor=" << sample.factor << " scaled=" << scaled
                                          << " at (" << x << ',' << y << ") RGB channel=" << channel
                                          << " expected=" << expected[channel] << " actual=" << actual << '\n';
                            }
                        }
                    }
                }
            }
        }
    }
}

void testRotation()
{
    ege::color_t pixels[16][16];
    makeMarkers(pixels);
    ege_test::Image source(16, 16);
    ege_test::Image target(48, 48);
    ege::color_t before[48][48];
    for (auto& row : before) {
        std::fill(row, row + 48, background);
    }
    if (!writePixels(source.value, pixels) || !writePixels(target.value, before)) {
        return;
    }
    EGE_CHECK_EQ(ege::putimage_rotate(target.value, nullptr, 24, 24, 0.5f, 0.5f, 0.0f), ege::grNullPointer);
    ege_test::checkPixels("null rotate source", target.value, before);
    EGE_CHECK_EQ(ege::putimage_rotatezoom(target.value, nullptr, 24, 24, 0.5f, 0.5f, 0.0f, 1.0f), ege::grNullPointer);
    ege_test::checkPixels("null rotatezoom source", target.value, before);

    const float angles[] = {0.0f, halfPi, 2.0f * halfPi};
    const int markers[][2] = {{-5, -5}, {5, -5}, {-5, 5}, {5, 5}, {0, 0}, {5, 0}};
    for (int rotateZoom = 0; rotateZoom <= 1; ++rotateZoom) {
        const char* name = rotateZoom ? "rotatezoom" : "rotate";
        for (int quarterTurns = 0; quarterTurns < 3; ++quarterTurns) {
            for (int zoom = 1; zoom <= (rotateZoom ? 2 : 1); ++zoom) {
                if (!writePixels(target.value, before)) {
                    return;
                }
                const int result = rotateZoom
                    ? ege::putimage_rotatezoom(target.value, source.value, 24, 24, 0.5f, 0.5f,
                                               angles[quarterTurns], static_cast<float>(zoom))
                    : ege::putimage_rotate(target.value, source.value, 24, 24, 0.5f, 0.5f, angles[quarterTurns]);
                ege_test::checkPixels("rotation source", source.value, pixels);
                if (!EGE_CHECK_EQ(result, ege::grOk)) {
                    continue;
                }
                const int extent = 8 * zoom;
                const ege::color_t* buffer = checkOutside(name, target.value, before,
                    24 - extent, 24 - extent, 24 + extent, 24 + extent);
                if (!buffer) {
                    return;
                }
                for (const auto& marker : markers) {
                    int x = marker[0] * zoom, y = marker[1] * zoom;
                    if (quarterTurns == 1) {
                        const int oldX = x;
                        x = -y;
                        y = oldX;
                    } else if (quarterTurns == 2) {
                        x = -x;
                        y = -y;
                    }
                    x += 24;
                    y += 24;
                    const ege::color_t expected = pixels[8 + marker[1]][8 + marker[0]] & 0x00ffffffU;
                    const ege::color_t actual = buffer[y * 48 + x] & 0x00ffffffU;
                    if (!EGE_CHECK_EQ(actual, expected)) {
                        std::cerr << name << " quarterTurns=" << quarterTurns << " zoom=" << zoom
                                  << " source offset=(" << marker[0] << ',' << marker[1]
                                  << ") target=(" << x << ',' << y << ") expected=0x" << std::hex
                                  << expected << " actual=0x" << actual << std::dec << '\n';
                    }
                }
            }
        }
    }
}

void testRectangularQuarterTurn()
{
    ege::color_t pixels[8][16];
    for (auto& row : pixels) {
        std::fill_n(row, 8, EGERGB(255, 0, 0));
        std::fill_n(row + 8, 8, EGERGB(0, 255, 0));
    }
    ege::color_t before[32][32];
    for (auto& row : before) {
        std::fill_n(row, 32, background);
    }
    ege_test::Image source(16, 8);
    ege_test::Image target(32, 32);
    if (!writePixels(source.value, pixels)) {
        return;
    }
    for (int withZoom = 0; withZoom <= 1; ++withZoom) {
        if (!writePixels(target.value, before)) {
            return;
        }
        const char* name = withZoom ? "rotatezoom 16x8" : "rotate 16x8";
        const int result = withZoom
            ? ege::putimage_rotatezoom(target.value, source.value, 16, 16, 0.5f, 0.5f, halfPi, 1.0f)
            : ege::putimage_rotate(target.value, source.value, 16, 16, 0.5f, 0.5f, halfPi);
        ege_test::checkPixels("quarter-turn source", source.value, pixels);
        if (!EGE_CHECK_EQ(result, ege::grOk)) {
            continue;
        }
        const ege::color_t* buffer = checkOutside(name, target.value, before, 12, 8, 20, 24);
        if (!buffer) {
            return;
        }
        // Both samples are inside the rotated 8x16 rectangle but outside the original 16x8.
        for (int y : {11, 21}) {
            const ege::color_t expected = y < 16 ? 0xff0000U : 0x00ff00U;
            if (!EGE_CHECK_EQ(buffer[y * 32 + 16] & 0xffffffU, expected)) {
                std::cerr << name << " quarter turn at (16," << y << ")\n";
            }
        }
    }
}

} // namespace

int main()
{
    testCopyAndClipping();
    testStretch();
    testTransparentColor();
    testAlphaFormats();
    testRotation();
    testRectangularQuarterTurn();
    return ege_test::finish("api.putimage");
}
