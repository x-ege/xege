#pragma once

#include "test_support.h"

namespace drawing
{

using ege::color_t;
constexpr int     side       = 64;
const color_t     background = EGERGB(11, 23, 37);
const color_t     ink        = EGERGB(239, 85, 45);
const color_t     fill       = EGERGB(31, 197, 89);
constexpr color_t rgb        = 0xffffffU;

inline bool prepare(ege::PIMAGE image)
{
    if (!ege_test::checkedBuffer("drawing canvas", image, side, side)) {
        return false;
    }
    ege::setbkcolor(background, image);
    ege::cleardevice(image);
    ege::ege_enable_aa(false, image);
    ege::setlinecolor(ink, image);
    ege::setlinestyle(ege::SOLID_LINE, 0, 1, image);
    ege::setfillcolor(fill, image);
    return true;
}

// GDI may discard the alpha channel on a DC draw. Check RGB for geometric samples.
inline void sample(const char* name, ege::PCIMAGE image, int x, int y, color_t expected, int radius = 0)
{
    const auto* pixels = ege_test::checkedBuffer(name, image, side, side);
    if (!pixels || !EGE_CHECK(x >= radius && y >= radius && x + radius < side && y + radius < side)) {
        return;
    }
    for (int j = y - radius; j <= y + radius; ++j) {
        for (int i = x - radius; i <= x + radius; ++i) {
            if ((pixels[j * side + i] & rgb) == (expected & rgb)) {
                return;
            }
        }
    }
    std::cerr << name << " at (" << x << ',' << y << ") radius=" << radius << " expected RGB=0x" << std::hex
              << (expected & rgb) << " center RGB=0x" << (pixels[y * side + x] & rgb) << std::dec << '\n';
    ++ege_test::failures();
}

// The allowed drawing box is half open. An empty box checks that nothing was drawn.
inline void guard(const char* name, ege::PCIMAGE image, int left = 0, int top = 0, int right = 0, int bottom = 0)
{
    const auto* pixels = ege_test::checkedBuffer(name, image, side, side);
    if (!pixels) {
        return;
    }
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            if ((x < left || x >= right || y < top || y >= bottom) && pixels[y * side + x] != background) {
                std::cerr << name << " changed guard pixel (" << x << ',' << y << "): ";
                EGE_CHECK_EQ(pixels[y * side + x], background);
                return;
            }
        }
    }
}

} // namespace drawing
