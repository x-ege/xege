#include "test_support.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace
{
using ege::color_t;
const color_t blue      = EGEARGB(93, 0, 0, 255);
const color_t red       = EGERGB(255, 0, 0);
const float   quarterPi = 0.7853981633974483f;

struct Point
{
    int x, y;
};

bool sameRgb(color_t actual, color_t expected, int tolerance)
{
    return std::abs(int(EGEGET_R(actual)) - int(EGEGET_R(expected))) <= tolerance &&
        std::abs(int(EGEGET_G(actual)) - int(EGEGET_G(expected))) <= tolerance &&
        std::abs(int(EGEGET_B(actual)) - int(EGEGET_B(expected))) <= tolerance;
}

int rotate(bool zoom, ege::PIMAGE target, ege::PCIMAGE source, int x, int y, float centerX, float centerY, float angle,
    float scale, bool transparent, int alpha, bool smooth)
{
    return zoom ?
        ege::putimage_rotatezoom(target, source, x, y, centerX, centerY, angle, scale, transparent, alpha, smooth) :
        ege::putimage_rotate(target, source, x, y, centerX, centerY, angle, transparent, alpha, smooth);
}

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
        const bool opaque    = alpha < 0 || alpha == 256;
        const int  tolerance = (smooth ? 2 : 0) + (opaque ? 0 : 1);
        checkSample("red half", left, opaque ? 255 : 128, opaque ? 0 : 127, tolerance);
        if (transparent) {
            EGE_CHECK_EQ(right, blue);
        } else {
            checkSample("zero texel without transparency", right, 0, opaque ? 0 : 127, tolerance);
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

void testViewport(bool zoom, bool smooth, bool transparent, bool defaultTarget, int alpha, int clip, int left = 3,
    int top = 2, int right = 9, int bottom = 7)
{
    color_t texture[6][8], initial[10][12];
    for (auto& row : texture) {
        std::fill_n(row, 8, red);
    }
    for (auto& row : initial) {
        std::fill_n(row, 12, blue);
    }
    ege_test::Image source(8, 6), target(12, 10);
    if (!ege_test::writePixels(source.value, texture) || !ege_test::writePixels(target.value, initial)) {
        return;
    }
    ege::setviewport(left, top, right, bottom, clip, target.value);
    const auto previous = ege::gettarget();
    if (defaultTarget) {
        EGE_CHECK_EQ(ege::settarget(target.value), ege::grOk);
    }
    const int first = ege_test::failures();
    // The non-central source anchor (1/4,1/2) maps to logical (2,3),
    // or (4,6) at scale two. Both rectangles therefore start at (left,top)
    // after applying the destination viewport origin.
    EGE_CHECK_EQ(rotate(zoom, defaultTarget ? nullptr : target.value, source.value, zoom ? 4 : 2, zoom ? 6 : 3, 0.25f,
                     0.5f, 0.0f, zoom ? 2.0f : 1.0f, transparent, alpha, smooth),
        ege::grOk);
    const auto* pixels = ege_test::checkedBuffer("rotation viewport", target.value, 12, 10);
    if (pixels) {
        int           guards = 0, samples = 0;
        const bool    opaque     = alpha < 0 || alpha == 256;
        const color_t expected   = opaque ? red : EGERGB(128, 0, 127);
        const int     tolerance  = (smooth ? 2 : 0) + (opaque ? 0 : 1);
        const int     drawRight  = std::min(left + (zoom ? 16 : 8), clip ? right : 12);
        const int     drawBottom = std::min(top + (zoom ? 12 : 6), clip ? bottom : 10);
        for (int y = 0; y < 10; ++y) {
            for (int x = 0; x < 12; ++x) {
                const bool inside = x >= left && x < drawRight && y >= top && y < drawBottom;
                if (inside ? !sameRgb(pixels[y * 12 + x], expected, tolerance) : pixels[y * 12 + x] != initial[y][x]) {
                    if (guards + samples == 0) {
                        std::cerr << "rotation viewport at (" << x << ',' << y << ") expected=0x" << std::hex
                                  << (inside ? expected : initial[y][x]) << " actual=0x" << pixels[y * 12 + x]
                                  << std::dec << " inside=" << inside << '\n';
                    }
                    inside ? ++samples : ++guards;
                }
            }
        }
        EGE_CHECK_EQ(guards, 0);
        EGE_CHECK_EQ(samples, 0);
    }
    ege_test::checkPixels("rotation viewport preserves source", source.value, texture);
    ege_test::checkViewport("after rotation", target.value, left, top, right, bottom, clip);
    if (defaultTarget) {
        EGE_CHECK(ege::gettarget() == target.value);
        EGE_CHECK_EQ(ege::settarget(previous), ege::grOk);
    }
    if (ege_test::failures() != first) {
        std::cerr << "viewport zoom=" << zoom << " smooth=" << smooth << " transparent=" << transparent
                  << " defaultTarget=" << defaultTarget << " alpha=" << alpha << " clip=" << clip << " bounds=(" << left
                  << ',' << top << ',' << right << ',' << bottom << ")\n";
    }
}

void testClippedTexture(bool zoom, bool smooth, bool transparent, int clip)
{
    color_t texture[6][8], initial[18][20], referenceInitial[48][48];
    for (int y = 0; y < 6; ++y) {
        for (int x = 0; x < 8; ++x) {
            texture[y][x] = x < 3 && y < 3 ? 0 : EGEARGB(181 + 5 * x, 31 + 23 * x, 19 + 37 * y, 7 + 5 * x + 9 * y);
        }
    }
    for (auto& row : initial) {
        std::fill_n(row, 20, blue);
    }
    for (auto& row : referenceInitial) {
        std::fill_n(row, 48, blue);
    }
    ege_test::Image source(8, 6), target(20, 18), reference(48, 48);
    if (!ege_test::writePixels(source.value, texture) || !ege_test::writePixels(reference.value, referenceInitial) ||
        !EGE_CHECK(target.value != nullptr))
    {
        return;
    }
    const int   first = ege_test::failures();
    const float scale = zoom ? 1.5f : 1.0f;
    // Use an angle without nearest-neighbor texel ties so this case isolates viewport translation.
    const float angle = 0.37f;
    EGE_CHECK_EQ(
        rotate(zoom, reference.value, source.value, 24, 24, 0.5f, 0.5f, angle, scale, transparent, 128, smooth),
        ege::grOk);
    const auto* full = ege_test::checkedBuffer("unclipped texture reference", reference.value, 48, 48);
    if (!full) {
        return;
    }
    ege::setviewport(5, 4, 15, 13, clip, target.value);
    for (const auto center : {Point{5, 5}, Point{13, 12}}) {
        if (!ege_test::writePixels(target.value, initial)) {
            return;
        }
        EGE_CHECK_EQ(rotate(zoom, target.value, source.value, center.x, center.y, 0.5f, 0.5f, angle, scale, transparent,
                         128, smooth),
            ege::grOk);
        color_t expected[18][20];
        for (int y = 0; y < 18; ++y) {
            for (int x = 0; x < 20; ++x) {
                // The solid-color tests establish geometry independently. Here
                // the full rendering supplies only a sampling reference: an
                // integer viewport translation and crop must preserve texels.
                const bool allowed = !clip || (x >= 5 && x < 15 && y >= 4 && y < 13);
                expected[y][x]     = allowed ? full[(y + 24 - 4 - center.y) * 48 + x + 24 - 5 - center.x] : blue;
            }
        }
        ege_test::checkPixels("viewport translation and crop preserve sampling", target.value, expected);
        ege_test::checkViewport("after textured rotation", target.value, 5, 4, 15, 13, clip);
    }
    ege_test::checkPixels("textured rotation preserves source", source.value, texture);
    if (ege_test::failures() != first) {
        std::cerr << "texture zoom=" << zoom << " smooth=" << smooth << " transparent=" << transparent
                  << " clip=" << clip << '\n';
    }
}

void testCanvasEdges(bool zoom, bool smooth, bool transparent, int alpha, float angle, int cx, int cy, bool intersects)
{
    color_t texture[6][8], initial[14][16];
    for (auto& row : texture) {
        std::fill_n(row, 8, red);
    }
    for (auto& row : initial) {
        std::fill_n(row, 16, blue);
    }
    ege_test::Image source(8, 6), target(16, 14);
    if (!ege_test::writePixels(source.value, texture) || !ege_test::writePixels(target.value, initial)) {
        return;
    }
    const int   first = ege_test::failures();
    const float scale = zoom ? 1.5f : 1.0f;
    EGE_CHECK_EQ(rotate(zoom, target.value, source.value, cx, cy, 0.5f, 0.5f, angle, scale, transparent, alpha, smooth),
        ege::grOk);
    const auto* pixels = ege_test::checkedBuffer("rotation canvas edges", target.value, 16, 14);
    if (pixels) {
        const double  cosine = std::cos(double(angle)), sine = std::sin(double(angle));
        const bool    opaque    = alpha < 0 || alpha == 256;
        const color_t expected  = opaque ? red : EGERGB(128, 0, 127);
        const int     tolerance = (smooth ? 2 : 0) + (opaque ? 0 : 1);
        int           guards = 0, samples = 0, interior = 0;
        for (int y = 0; y < 14; ++y) {
            for (int x = 0; x < 16; ++x) {
                // Independently invert the continuous clockwise transform.
                // A 1.5-pixel band allows integer vertex and scanline rounding.
                // Every pixel beyond that band remains an exact ARGB guard.
                const double dx = x + 0.5 - cx, dy = y + 0.5 - cy;
                const double sx      = (cosine * dx + sine * dy) / scale + 4.0;
                const double sy      = (-sine * dx + cosine * dy) / scale + 3.0;
                const double edge    = std::min(std::min(sx, 8.0 - sx), std::min(sy, 6.0 - sy)) * scale;
                const bool   outside = edge < -1.5, inside = edge > 1.5;
                interior += inside;
                if ((outside && pixels[y * 16 + x] != initial[y][x]) ||
                    (inside && !sameRgb(pixels[y * 16 + x], expected, tolerance)))
                {
                    if (guards + samples == 0) {
                        std::cerr << "rotation canvas edge at (" << x << ',' << y << ") expected=0x" << std::hex
                                  << (inside ? expected : initial[y][x]) << " actual=0x" << pixels[y * 16 + x]
                                  << std::dec << " inside=" << inside << '\n';
                    }
                    inside ? ++samples : ++guards;
                }
            }
        }
        EGE_CHECK_EQ(guards, 0);
        EGE_CHECK_EQ(samples, 0);
        EGE_CHECK_EQ(interior > 0, intersects);
        if (!intersects) {
            ege_test::checkPixels("fully offscreen rotation preserves destination", target.value, initial);
        }
    }
    ege_test::checkPixels("canvas clipping preserves texture", source.value, texture);
    if (ege_test::failures() != first) {
        std::cerr << "canvas zoom=" << zoom << " smooth=" << smooth << " transparent=" << transparent
                  << " alpha=" << alpha << " angle=" << angle << " center=(" << cx << ',' << cy << ")\n";
    }
}

void testNonzeroTextureTransparency(bool zoom, bool smooth, int alpha)
{
    color_t texture[6][8], initial[18][20];
    for (int y = 0; y < 6; ++y) {
        for (int x = 0; x < 8; ++x) {
            texture[y][x] = EGEARGB(181 + 5 * x, 31 + 23 * x, 19 + 37 * y, 7 + 5 * x + 9 * y);
        }
    }
    for (int y = 0; y < 18; ++y) {
        for (int x = 0; x < 20; ++x) {
            initial[y][x] = EGEARGB(90 + y, 9 + x, 17 + y, 83 + x + y);
        }
    }
    ege_test::Image source(8, 6), opaque(20, 18), transparent(20, 18);
    if (!ege_test::writePixels(source.value, texture)) {
        return;
    }
    const float scale = zoom ? 1.5f : 1.0f;
    for (float angle : {0.0f, 0.37f, -0.37f}) {
        for (const auto center : {Point{-2, 0}, Point{0, 3}, Point{3, 0}, Point{3, 3}, Point{17, 15}}) {
            if (!ege_test::writePixels(opaque.value, initial) || !ege_test::writePixels(transparent.value, initial)) {
                return;
            }
            const int first = ege_test::failures();
            EGE_CHECK_EQ(rotate(zoom, opaque.value, source.value, center.x, center.y, 0.5f, 0.5f, angle, scale, false,
                             alpha, smooth),
                ege::grOk);
            EGE_CHECK_EQ(rotate(zoom, transparent.value, source.value, center.x, center.y, 0.5f, 0.5f, angle, scale,
                             true, alpha, smooth),
                ege::grOk);
            const auto* reference = ege_test::checkedBuffer("nonzero texture reference", opaque.value, 20, 18);
            if (!reference) {
                return;
            }
            // Every texel (and filtered sample) is nonzero. Enabling the zero
            // color key must therefore leave both sampling and coverage intact,
            // including when scanline endpoints lie left of the canvas.
            color_t expected[18][20];
            std::memcpy(expected, reference, sizeof expected);
            EGE_CHECK(std::memcmp(expected, initial, sizeof expected) != 0);
            ege_test::checkPixels("nonzero texels ignore transparency toggle", transparent.value, expected);
            if (ege_test::failures() != first) {
                std::cerr << "nonzero texture zoom=" << zoom << " smooth=" << smooth << " alpha=" << alpha
                          << " angle=" << angle << " center=(" << center.x << ',' << center.y << ")\n";
            }
        }
    }
    ege_test::checkPixels("nonzero texture rotation preserves source", source.value, texture);
}

void testInterpolation()
{
    color_t texture[8][8];
    for (auto& row : texture) {
        std::fill_n(row, 4, red);
        std::fill_n(row + 4, 4, EGERGB(0, 0, 255));
    }
    const color_t background = EGEARGB(61, 0, 255, 0);
    color_t       initial[40][40];
    for (auto& row : initial) {
        std::fill_n(row, 40, background);
    }
    ege_test::Image source(8, 8), target(40, 40);
    if (!ege_test::writePixels(source.value, texture) || !ege_test::writePixels(target.value, initial)) {
        return;
    }
    EGE_CHECK_EQ(ege::putimage_rotate(target.value, nullptr, 16, 16, 0.5f, 0.5f, 0, false, 0), ege::grNullPointer);
    EGE_CHECK_EQ(
        ege::putimage_rotatezoom(target.value, nullptr, 16, 16, 0.5f, 0.5f, 0, 1, false, 0), ege::grNullPointer);
    ege_test::checkPixels("null source preserves destination", target.value, initial);
    for (bool smooth : {false, true}) {
        if (!ege_test::writePixels(target.value, initial)) {
            return;
        }
        EGE_CHECK_EQ(
            ege::putimage_rotatezoom(target.value, source.value, 20, 20, 0.5f, 0.5f, 0.0f, 4.0f, false, -1, smooth),
            ege::grOk);
        const auto* pixels = ege_test::checkedBuffer("interpolation", target.value, 40, 40);
        if (!pixels) {
            return;
        }
        int intermediate = 0;
        for (int x = 7; x < 33; ++x) {
            auto c = pixels[16 * 40 + x];
            EGE_CHECK_EQ(EGEGET_G(c), 0);
            EGE_CHECK(int(EGEGET_R(c)) + int(EGEGET_B(c)) >= 251);
            if (EGEGET_R(c) > 0 && EGEGET_B(c) > 0) {
                ++intermediate;
            }
        }
        EGE_CHECK_EQ(intermediate > 0, smooth);
        int guards = 0;
        for (int y = 0; y < 40; ++y) {
            for (int x = 0; x < 40; ++x) {
                if ((x < 4 || x >= 36 || y < 4 || y >= 36) && pixels[y * 40 + x] != initial[y][x]) {
                    ++guards;
                }
            }
        }
        EGE_CHECK_EQ(guards, 0);
        ege_test::checkPixels("interpolation preserves texture", source.value, texture);
    }
}
} // namespace

int main()
{
    for (bool zoom : {false, true}) {
        for (bool smooth : {false, true}) {
            for (int alpha : {128, 256}) {
                testNonzeroTextureTransparency(zoom, smooth, alpha);
            }
            for (bool transparent : {false, true}) {
                for (int alpha : {-1, 128, 0, 256}) {
                    testRotation(zoom, smooth, transparent, alpha);
                }
                // testRotation covers the -1/256 opaque aliases. Exercise each
                // distinct scanline blend path once in the clipping cases.
                for (int alpha : {128, 256}) {
                    for (float angle : {0.0f, quarterPi, -quarterPi}) {
                        for (int cx : {0, 15}) {
                            for (int cy : {0, 13}) {
                                testCanvasEdges(zoom, smooth, transparent, alpha, angle, cx, cy, true);
                            }
                        }
                        for (const auto center : {Point{-20, 7}, Point{36, 7}, Point{8, -20}, Point{8, 34}}) {
                            testCanvasEdges(zoom, smooth, transparent, alpha, angle, center.x, center.y, false);
                        }
                    }
                    for (bool defaultTarget : {false, true}) {
                        for (int clip : {1, 0}) {
                            testViewport(zoom, smooth, transparent, defaultTarget, alpha, clip);
                        }
                    }
                }
                for (int clip : {1, 0}) {
                    testViewport(zoom, smooth, transparent, false, 256, clip, -3, -2, 7, 6);
                    testViewport(zoom, smooth, transparent, false, 256, clip, 11, 9, 15, 14);
                    testViewport(zoom, smooth, transparent, false, 256, clip, 3, 2, 3, 7);
                    testViewport(zoom, smooth, transparent, false, 256, clip, 3, 2, 9, 2);
                    testViewport(zoom, smooth, transparent, false, 256, clip, 15, 2, 21, 8);
                    testViewport(zoom, smooth, transparent, false, 256, clip, 3, 12, 9, 18);
                    testViewport(zoom, smooth, transparent, false, 256, clip, -12, -10, -4, -4);
                    testClippedTexture(zoom, smooth, transparent, clip);
                }
            }
        }
    }
    testInterpolation();
    return ege_test::finish("api.rotate_blend");
}
