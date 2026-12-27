#include "test_support.h"

#include <algorithm>
#include <cstdlib>

namespace
{
using ege::color_t;
const color_t blue      = EGEARGB(93, 0, 0, 255);
const color_t red       = EGERGB(255, 0, 0);
const float   quarterPi = 0.7853981633974483f;

void checkSample(const char* name, color_t pixel, int r, int b, int tolerance)
{
    if (!EGE_CHECK(std::abs(int(EGEGET_R(pixel)) - r) <= tolerance && EGEGET_G(pixel) == 0 &&
            std::abs(int(EGEGET_B(pixel)) - b) <= tolerance))
    {
        std::cerr << name << " expected RGB=(" << r << ",0," << b << ") tolerance=" << tolerance << " actual=0x"
                  << std::hex << pixel << std::dec << '\n';
    }
}

void testRotation(bool zoom, bool smooth, bool transparent, int alpha)
{
    color_t texture[16][16] = {};
    for (auto& row : texture) {
        std::fill_n(row, 8, red);
    }
    color_t initial[48][48];
    for (auto& row : initial) {
        std::fill_n(row, 48, blue);
    }
    ege_test::Image source(16, 16), target(48, 48);
    if (!ege_test::writePixels(source.value, texture) || !ege_test::writePixels(target.value, initial)) {
        return;
    }
    const int first  = ege_test::failures();
    const int result = zoom ?
        ege::putimage_rotatezoom(
            target.value, source.value, 24, 24, 0.5f, 0.5f, quarterPi, 1.5f, transparent, alpha, smooth) :
        ege::putimage_rotate(target.value, source.value, 24, 24, 0.5f, 0.5f, quarterPi, transparent, alpha, smooth);
    EGE_CHECK_EQ(result, ege::grOk);
    ege_test::checkPixels("rotation preserves texture", source.value, texture);
    const auto* pixels = ege_test::checkedBuffer("rotation", target.value, 48, 48);
    if (!pixels) {
        return;
    }
    if (alpha == 0) {
        ege_test::checkPixels("zero opacity preserves all destination channels", target.value, initial);
    } else {
        // At 45 degrees, offsets (-d,-d) and (d,d) are safely inside opposite halves.
        const int     d     = zoom ? 5 : 3;
        const color_t left  = pixels[(24 - d) * 48 + 24 - d];
        const color_t right = pixels[(24 + d) * 48 + 24 + d];
        // Fixed-point filtering can truncate one unit per interpolation axis and one for blending.
        const int tolerance = (smooth ? 2 : 0) + (alpha < 0 ? 0 : 1);
        checkSample("red half", left, alpha < 0 ? 255 : 128, alpha < 0 ? 0 : 127, tolerance);
        if (transparent) {
            EGE_CHECK_EQ(right, blue);
        } else {
            checkSample("zero texel without transparency", right, 0, alpha < 0 ? 0 : 127, tolerance);
        }
        // A square of side 16 or 24 rotated by 45 degrees fits in a diamond
        // of Manhattan radius ceil(side/sqrt(2)). Allow a pixel for rounding.
        const int radius  = zoom ? 18 : 13;
        int       changed = 0;
        for (int y = 0; y < 48; ++y) {
            for (int x = 0; x < 48; ++x) {
                if (std::abs(y - 24) + std::abs(x - 24) > radius && pixels[y * 48 + x] != blue) {
                    ++changed;
                }
            }
        }
        EGE_CHECK_EQ(changed, 0);
    }
    if (ege_test::failures() != first) {
        std::cerr << "rotate zoom=" << zoom << " smooth=" << smooth << " transparent=" << transparent
                  << " alpha=" << alpha << '\n';
    }
}

void testInterpolation()
{
    color_t texture[8][8];
    for (auto& row : texture) {
        std::fill_n(row, 4, red);
        std::fill_n(row + 4, 4, EGERGB(0, 0, 255));
    }
    ege_test::Image source(8, 8), target(32, 32);
    if (!ege_test::writePixels(source.value, texture) || !EGE_CHECK(target.value != nullptr)) {
        return;
    }
    EGE_CHECK_EQ(ege::putimage_rotate(target.value, nullptr, 16, 16, 0.5f, 0.5f, 0, false, 0), ege::grNullPointer);
    EGE_CHECK_EQ(
        ege::putimage_rotatezoom(target.value, nullptr, 16, 16, 0.5f, 0.5f, 0, 1, false, 0), ege::grNullPointer);
    for (bool smooth : {false, true}) {
        ege::setbkcolor(EGERGB(0, 255, 0), target.value);
        ege::cleardevice(target.value);
        EGE_CHECK_EQ(
            ege::putimage_rotatezoom(target.value, source.value, 16, 16, 0.5f, 0.5f, 0.0f, 4.0f, false, -1, smooth),
            ege::grOk);
        const auto* pixels = ege_test::checkedBuffer("interpolation", target.value, 32, 32);
        if (!pixels) {
            return;
        }
        int intermediate = 0;
        for (int x = 3; x < 29; ++x) {
            auto c = pixels[12 * 32 + x];
            EGE_CHECK_EQ(EGEGET_G(c), 0);
            EGE_CHECK(int(EGEGET_R(c)) + int(EGEGET_B(c)) >= 251);
            if (EGEGET_R(c) > 0 && EGEGET_B(c) > 0) {
                ++intermediate;
            }
        }
        EGE_CHECK_EQ(intermediate > 0, smooth);
    }
}
} // namespace

int main()
{
    for (bool zoom : {false, true}) {
        for (bool smooth : {false, true}) {
            for (bool transparent : {false, true}) {
                for (int alpha : {-1, 128, 0}) {
                    testRotation(zoom, smooth, transparent, alpha);
                }
            }
        }
    }
    testInterpolation();
    return ege_test::finish("api.rotate_blend");
}
