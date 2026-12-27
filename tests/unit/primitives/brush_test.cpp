#include "drawing_checks.h"

#include <cstdlib>

namespace
{
using namespace drawing;
const color_t red   = EGERGB(255, 0, 0);
const color_t green = EGERGB(0, 255, 0);
const color_t blue  = EGERGB(0, 0, 255);

// A primary red-to-blue brush should have no green, conserve R+B and progress
// monotonically. Linear and radial gradients run in opposite directions here.
void checkRamp(const char* name, ege::PCIMAGE image, int start, int end)
{
    const auto* pixels = ege_test::checkedBuffer(name, image, side, side);
    if (!pixels) {
        return;
    }
    int previous = -1;
    for (int x = start; x <= end; ++x) {
        const auto c = pixels[32 * side + x];
        const int  r = EGEGET_R(c), g = EGEGET_G(c), b = EGEGET_B(c);
        if (!EGE_CHECK(g == 0 && std::abs(r + b - 255) <= 1 && b >= previous)) {
            std::cerr << name << " x=" << x << " rgb=" << r << ',' << g << ',' << b << " previous blue=" << previous
                      << '\n';
            return;
        }
        previous = b;
    }
    EGE_CHECK(EGEGET_B(pixels[32 * side + start]) < 24);
    const int mid = EGEGET_B(pixels[32 * side + (start + end) / 2]);
    EGE_CHECK(mid >= 110 && mid <= 145);
    EGE_CHECK(previous > 231);
}

void testGradients(ege::PIMAGE image)
{
    const ege::ege_point corners[] = {{8, 8}, {56, 8}, {56, 56}, {8, 56}};
    ege::ege_setpattern_lineargradient(8, 8, red, 56, 8, blue, image);
    ege::ege_fillrect(8, 8, 48, 48, image);
    checkRamp("linear", image, 9, 54);
    guard("linear", image, 8, 8, 56, 56);

    ege::cleardevice(image);
    ege::ege_setpattern_pathgradient({32, 32}, red, 4, corners, 1, &blue, image);
    ege::ege_fillpoly(4, corners, image);
    checkRamp("path", image, 32, 55);
    guard("path", image, 8, 8, 56, 56);

    ege::cleardevice(image);
    ege::ege_setpattern_ellipsegradient({32, 32}, red, 8, 8, 48, 48, blue, image);
    ege::ege_fillellipse(8, 8, 48, 48, image);
    checkRamp("ellipse", image, 32, 55);
    sample("ellipse corner", image, 10, 10, background);
    guard("ellipse", image, 8, 8, 56, 56);

    ege::ege_setpattern_none(image);
    ege::cleardevice(image);
    ege::ege_fillrect(8, 8, 48, 48, image);
    sample("solid brush restored", image, 12, 32, fill);
    sample("solid brush restored", image, 50, 32, fill);
    EGE_CHECK_EQ(ege::getfillcolor(image), fill);

    const ege::ege_colpoint triangle[] = {{8, 8, red}, {48, 8, green}, {8, 48, blue}};
    ege::cleardevice(image);
    ege::fillpoly_gradient(2, triangle, image);
    guard("too few vertices", image);
    ege::fillpoly_gradient(3, triangle, image);
    const auto* pixels = ege_test::checkedBuffer("triangle", image, side, side);
    if (!pixels) {
        return;
    }
    // Check barycentric interpolation away from rasterised edges. A one-pixel
    // shift on either 40-pixel axis changes its channel by at most seven.
    for (int y = 10; y <= 44; y += 2) {
        for (int x = 10; x + y <= 53; x += 2) {
            const auto c = pixels[y * side + x];
            const int  g = (x - 8) * 255 / 40, b = (y - 8) * 255 / 40;
            if (!EGE_CHECK(std::abs(int(EGEGET_R(c)) - (255 - g - b)) <= 14 && std::abs(int(EGEGET_G(c)) - g) <= 7 &&
                    std::abs(int(EGEGET_B(c)) - b) <= 7))
            {
                std::cerr << "triangle (" << x << ',' << y << ") RGB=0x" << std::hex << (c & rgb) << std::dec << '\n';
                return;
            }
        }
    }
    sample("outside hypotenuse", image, 40, 40, background);
    guard("triangle", image, 8, 8, 49, 49);

    // Translate the same triangle to viewport coordinates and reverse its winding.
    // The clip lies strictly inside the triangle, so there are no edge pixels in the comparison.
    color_t expected[side][side];
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            expected[y][x] = x >= 12 && x < 26 && y >= 14 && y < 26 ? pixels[y * side + x] : background;
        }
    }
    const ege::ege_colpoint reversed[] = {{-4, -6, red}, {-4, 34, blue}, {36, -6, green}};
    ege::cleardevice(image);
    auto previous = ege::gettarget();
    EGE_CHECK_EQ(ege::settarget(image), ege::grOk);
    ege::setviewport(12, 14, 26, 26, 1);
    ege::fillpoly_gradient(3, reversed);
    EGE_CHECK_EQ(ege::settarget(previous), ege::grOk);
    guard("gradient viewport", image, 12, 14, 26, 26);
    ege_test::checkPixels("gradient winding and viewport origin", image, expected, rgb);
    ege::setviewport(0, 0, side, side, 0, image);
}

void testGradientStrip(ege::PIMAGE image)
{
    // The repository tutorial uses TL, BL, TR, BR: two triangles sharing BL--TR.
    // Test that existing order independently of the perimeter-order diagnostic.
    const ege::ege_colpoint solid[] = {{8, 8, ink}, {8, 56, ink}, {56, 8, ink}, {56, 56, ink}};
    const auto solidExpected = [](int x, int y) { return x >= 8 && x < 56 && y >= 8 && y < 56 ? ink : background; };
    color_t    expected[side][side];
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            expected[y][x] = solidExpected(x, y);
        }
    }
    ege::cleardevice(image);
    ege::fillpoly_gradient(4, solid, image);
    ege_test::saveComparison("brush", image, side, side, solidExpected);
    ege_test::checkPixels("tutorial gradient strip coverage", image, expected, rgb);
    guard("tutorial gradient strip", image, 8, 8, 56, 56);

    const color_t           white    = EGERGB(255, 255, 255);
    const ege::ege_colpoint colors[] = {{8, 8, red}, {8, 56, green}, {56, 8, blue}, {56, 56, white}};
    ege::cleardevice(image);
    ege::fillpoly_gradient(4, colors, image);
    const auto* pixels = ege_test::checkedBuffer("four-color gradient strip", image, side, side);
    if (!pixels) {
        return;
    }
    // For u=(x-8)/48 and v=(y-8)/48, the two triangles have
    // (R,G,B)=255*(abs(1-u-v),v,u). Sample both triangles and their seam,
    // two pixels inside the outer edges. Allow one pixel of raster placement
    // plus channel quantisation: 12 red levels and 7 green/blue levels.
    bool colorMismatch = false;
    for (int y = 10; y <= 53; ++y) {
        for (int x = 10; x <= 53; ++x) {
            const auto c = pixels[y * side + x];
            const int  r = std::abs(64 - x - y) * 255 / 48;
            const int  g = (y - 8) * 255 / 48, b = (x - 8) * 255 / 48;
            if (std::abs(int(EGEGET_R(c)) - r) > 12 || std::abs(int(EGEGET_G(c)) - g) > 7 ||
                std::abs(int(EGEGET_B(c)) - b) > 7)
            {
                if (!colorMismatch) {
                    std::cerr << "four-color gradient strip (" << x << ',' << y << ") expected RGB=" << r << ',' << g
                              << ',' << b << " actual=" << int(EGEGET_R(c)) << ',' << int(EGEGET_G(c)) << ','
                              << int(EGEGET_B(c)) << '\n';
                }
                colorMismatch = true;
            }
        }
    }
    EGE_CHECK(!colorMismatch);
    guard("four-color gradient strip", image, 8, 8, 56, 56);

    // Keep the same physical square while translating its logical coordinates.
    // The viewport cuts both triangles, including their shared diagonal.
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            expected[y][x] = x >= 12 && x < 44 && y >= 14 && y < 46 ? pixels[y * side + x] : background;
        }
    }
    const ege::ege_colpoint translated[] = {{-4, -6, red}, {-4, 42, green}, {44, -6, blue}, {44, 42, white}};
    ege::cleardevice(image);
    auto previous = ege::gettarget();
    EGE_CHECK_EQ(ege::settarget(image), ege::grOk);
    ege::setviewport(12, 14, 44, 46, 1);
    ege::fillpoly_gradient(4, translated);
    EGE_CHECK_EQ(ege::settarget(previous), ege::grOk);
    ege_test::checkPixels("four-point gradient viewport origin and clipping", image, expected, rgb);
    guard("four-point gradient viewport", image, 12, 14, 44, 46);
    ege::setviewport(0, 0, side, side, 0, image);
}

void testTexture(ege::PIMAGE image)
{
    ege_test::Image tile(8, 8);
    color_t         colors[8][8];
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            colors[y][x] = y < 4 ? (x < 4 ? red : green) : (x < 4 ? blue : ink);
        }
    }
    if (!ege_test::writePixels(tile.value, colors)) {
        return;
    }
    ege::cleardevice(image);
    const ege::ege_rect dest = {12, 8, 8, 8};
    ege::ege_gentexture(false, tile.value);
    ege::ege_puttexture(tile.value, dest, image);
    guard("texture disabled", image);
    ege::ege_gentexture(true, tile.value);

    for (int variant = 0; variant < 3; ++variant) {
        ege::cleardevice(image);
        if (variant == 0) {
            ege::ege_drawimage(tile.value, 12, 8, image);
        } else if (variant == 1) {
            ege::ege_puttexture(tile.value, 12, 8, 8, 8, image);
        } else {
            ege::ege_puttexture(tile.value, dest, image);
        }
        const auto* pixels = ege_test::checkedBuffer("tile copy", image, side, side);
        if (!pixels) {
            return;
        }
        for (int y = 0; y < 8; ++y) {
            for (int x = 0; x < 8; ++x) {
                if (!EGE_CHECK_EQ(pixels[(y + 8) * side + 12 + x] & rgb, colors[y][x] & rgb)) {
                    std::cerr << "copy variant=" << variant << " source=(" << x << ',' << y << ")\n";
                    return;
                }
            }
        }
        guard("tile copy", image, 12, 8, 20, 16);
    }
    // Select just the green top-right quadrant, then stretch it 3x horizontally.
    for (bool texture : {false, true}) {
        ege::cleardevice(image);
        if (texture) {
            ege::ege_puttexture(tile.value, {20, 24, 12, 8}, {4, 0, 4, 4}, image);
        } else {
            ege::ege_drawimage(tile.value, 20, 24, 12, 8, 4, 0, 4, 4, image);
        }
        sample("source crop", image, 23, 26, green);
        sample("stretched crop", image, 28, 29, green);
        guard("scaled destination", image, 20, 24, 32, 32);
    }
    ege::cleardevice(image);
    ege::ege_setpattern_texture(tile.value, 0, 0, 8, 8, image);
    ege::ege_fillrect(8, 8, 32, 32, image);
    for (int y = 10; y < 40; y += 4) {
        for (int x = 10; x < 40; x += 4) {
            sample("tiled brush", image, x, y, colors[y % 8][x % 8]);
        }
    }
    guard("tiled brush", image, 8, 8, 40, 40);
    ege::ege_setpattern_none(image);
    ege_test::checkPixels("texture source", tile.value, colors);
    ege::ege_gentexture(false, tile.value);
    ege::cleardevice(image);
    ege::ege_puttexture(tile.value, dest, image);
    guard("texture released", image);
}

void testScaledFillAndClear(ege::PIMAGE image)
{
    color_t expected[side][side];
    ege::ege_transform_scale(2, 3, image);
    ege::ege_fillrect(5, 4, 12, 8, image);
    ege::ege_transform_reset(image);
    ege::ege_fillrect(42, 10, 6, 5, image);
    for (int y = 0; y < side; ++y) {
        for (int x = 0; x < side; ++x) {
            bool scaled    = x >= 10 && x < 34 && y >= 12 && y < 36;
            bool plain     = x >= 42 && x < 48 && y >= 10 && y < 15;
            expected[y][x] = scaled || plain ? fill : background;
        }
    }
    ege_test::checkPixels("scale and reset", image, expected, rgb);
    ege::setviewport(16, 8, 28, 22, 1, image);
    ege::clearviewport(image);
    for (int y = 8; y < 22; ++y) {
        for (int x = 16; x < 28; ++x) {
            expected[y][x] = background;
        }
    }
    ege_test::checkPixels("clearviewport", image, expected, rgb);
    ege_test::checkViewport("clearviewport", image, 16, 8, 28, 22, 1);
}

} // namespace

int main()
{
    ege_test::Image canvas(side, side);
    if (prepare(canvas.value)) {
        testGradients(canvas.value);
        testGradientStrip(canvas.value);
        testTexture(canvas.value);
        testScaledFillAndClear(canvas.value);
    }
    return ege_test::finish("api.brush");
}
