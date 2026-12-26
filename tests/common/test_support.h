#pragma once

#include <graphics.h>

#include <cstddef>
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

template <std::size_t Height, std::size_t Width>
void checkPixels(const char* input, PCIMAGE image, const color_t (&expected)[Height][Width])
{
    if (!EGE_CHECK(image != nullptr) ||
        !EGE_CHECK_EQ(getwidth(image), static_cast<int>(Width)) ||
        !EGE_CHECK_EQ(getheight(image), static_cast<int>(Height))) {
        return;
    }
    const color_t* pixels = getbuffer(image);
    if (!EGE_CHECK(pixels != nullptr)) {
        return;
    }

    std::size_t differences = 0;
    for (std::size_t y = 0; y < Height; ++y) {
        for (std::size_t x = 0; x < Width; ++x) {
            const color_t actual = pixels[y * Width + x];
            if (actual == expected[y][x]) {
                continue;
            }
            ++differences;
            if (differences == 1) {
                std::cerr << input << " ARGB32 at (" << x << ',' << y << ") expected=0x"
                          << std::hex << expected[y][x] << " actual=0x" << actual << std::dec;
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
