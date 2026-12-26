#pragma once

#include <graphics.h>

#include <cstddef>
#include <cstring>
#include <iostream>

namespace ege {
namespace test {

class Image final {
public:
    Image(int width, int height) : value(ege::newimage(width, height)) {}
    ~Image() { ege::delimage(value); }
    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;

    ege::PIMAGE value = nullptr;
};

inline int& failures()
{
    static int value = 0;
    return value;
}

inline bool check(bool condition, const char* expression, const char* file, int line)
{
    if (!condition) {
        std::cerr << file << ':' << line << ": check failed: " << expression << '\n';
        ++failures();
    }
    return condition;
}

#define EGE_CHECK(condition) ::ege::test::check((condition), #condition, __FILE__, __LINE__)

template <typename Actual, typename Expected>
inline bool checkEqual(Actual actual, Expected expected, const char* input, const char* file, int line)
{
    if (actual == expected) {
        return true;
    }
    std::cerr << file << ':' << line << ": " << input << " expected=" << expected
              << " actual=" << actual << '\n';
    ++failures();
    return false;
}

#define EGE_CHECK_EQ(actual, expected) \
    ::ege::test::checkEqual((actual), (expected), #actual, __FILE__, __LINE__)

inline bool checkViewport(const char* input, PCIMAGE image, int left, int top, int right, int bottom, int clip)
{
    if (!EGE_CHECK(image != nullptr)) {
        return false;
    }
    int l = -1, t = -1, r = -1, b = -1, enabled = -1;
    getviewport(&l, &t, &r, &b, &enabled, image);
    if (l == left && t == top && r == right && b == bottom && enabled == clip) {
        return true;
    }
    std::cerr << input << " viewport expected=(" << left << ',' << top << ',' << right << ','
              << bottom << ") clip=" << clip << " actual=(" << l << ',' << t << ',' << r << ','
              << b << ") clip=" << enabled << '\n';
    ++failures();
    return false;
}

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

inline const color_t* checkedBuffer(const char* input, PCIMAGE image, int width, int height)
{
    if (!EGE_CHECK(image != nullptr)) {
        std::cerr << input << " has no image\n";
        return nullptr;
    }
    const int actualWidth = getwidth(image), actualHeight = getheight(image);
    if (actualWidth != width || actualHeight != height) {
        std::cerr << input << " size expected=" << width << 'x' << height
                  << " actual=" << actualWidth << 'x' << actualHeight << '\n';
        ++failures();
        return nullptr;
    }
    const color_t* pixels = getbuffer(image);
    if (!EGE_CHECK(pixels != nullptr)) {
        std::cerr << input << " has no pixel buffer\n";
    }
    return pixels;
}

template <std::size_t Height, std::size_t Width>
void checkPixels(const char* input, PCIMAGE image, const color_t (&expected)[Height][Width],
                 color_t mask = 0xffffffffU)
{
    const color_t* pixels = checkedBuffer(input, image, static_cast<int>(Width), static_cast<int>(Height));
    if (!pixels) {
        return;
    }

    std::size_t differences = 0;
    for (std::size_t y = 0; y < Height; ++y) {
        for (std::size_t x = 0; x < Width; ++x) {
            const color_t actual = pixels[y * Width + x];
            if ((actual & mask) == (expected[y][x] & mask)) {
                continue;
            }
            ++differences;
            if (differences == 1) {
                int left, top, right, bottom, clip;
                getviewport(&left, &top, &right, &bottom, &clip, image);
                std::cerr << input << " viewport=(" << left << ',' << top << ',' << right
                          << ',' << bottom << ") clip=" << clip << " logical=("
                          << static_cast<long long>(x) - left << ','
                          << static_cast<long long>(y) - top << ") "
                          << (mask == 0xffffffffU ? "ARGB32" : "RGB") << " at ("
                          << x << ',' << y << ") expected=0x"
                          << std::hex << (expected[y][x] & mask) << " actual=0x"
                          << (actual & mask) << std::dec;
            }
        }
    }
    if (differences != 0) {
        std::cerr << " differing pixels=" << differences << '\n';
        ++failures();
    }
}

inline int finish(const char* suite)
{
    if (failures() != 0) {
        std::cerr << failures() << ' ' << suite << " check(s) failed\n";
        return 1;
    }
    std::cout << suite << " checks passed\n";
    return 0;
}

} // namespace test
} // namespace ege

// Preserve the existing test-only call sites while keeping every
// implementation inside the repository's ege namespace.
namespace ege_test = ::ege::test;
