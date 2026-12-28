#include "test_support.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>

namespace
{

using namespace ege;

constexpr int              width      = 80;
constexpr int              height     = 64;
const color_t              background = EGERGB(9, 13, 31);
const color_t              fill       = EGERGB(32, 212, 96);
const color_t              lineColor  = EGERGB(230, 77, 41);
const ege_transform_matrix shift      = {1, 0, 0, 1, 6, 4};

void checkBounds(const char* name, ege_rect actual, float x, float y, float w, float h)
{
    if (!EGE_CHECK(std::abs(actual.x - x) <= 0.01f && std::abs(actual.y - y) <= 0.01f &&
            std::abs(actual.w - w) <= 0.01f && std::abs(actual.h - h) <= 0.01f))
    {
        std::cerr << name << " expected=(" << x << ',' << y << ',' << w << ',' << h << ") actual=(" << actual.x << ','
                  << actual.y << ',' << actual.w << ',' << actual.h << ")\n";
    }
}

void checkLast(const ege_path& path, float x, float y)
{
    const auto last = ege_path_lastpoint(&path);
    EGE_CHECK_EQ(last.x, x);
    EGE_CHECK_EQ(last.y, y);
}

void clear(PIMAGE image)
{
    std::fill_n(getbuffer(image), getwidth(image) * getheight(image), background);
}

void checkPixel(PCIMAGE image, int x, int y, color_t expected)
{
    const auto    actual = getbuffer(image)[y * getwidth(image) + x];
    const color_t mask   = expected == background ? 0xffffffffU : 0xffffffU;
    if (!EGE_CHECK_EQ(actual & mask, expected & mask)) {
        std::cerr << "path pixel at (" << x << ',' << y << ")\n";
    }
}

void testRotatedDeviceHits()
{
    ege_test::Image canvas(120, 100);
    const auto      image = canvas.value;
    if (!ege_test::checkedBuffer("rotated device path hits", image, 120, 100)) {
        return;
    }
    clear(image);
    ege_enable_aa(false, image);
    setfillcolor(fill, image);
    setlinecolor(lineColor, image);
    setlinestyle(SOLID_LINE, 0, 4, image);
    setlinewidth(4, image);
    ege_path box;
    ege_path_addrect(&box, 0, 0, 20, 20);

    // Viewport (3,7), translation (90,30), 90 degrees and scale (2,3)
    // map (x,y) to the device point (93-3y,37+2x).
    setviewport(3, 7, 120, 100, 0, image);
    ege_transform_translate(90, 30, image);
    ege_transform_rotate(90, image);
    ege_transform_scale(2, 3, image);
    ege_fillpath(&box, image);
    color_t expected[100][120];
    for (int y = 0; y < 100; ++y) {
        for (int x = 0; x < 120; ++x) {
            expected[y][x] = x >= 33 && x < 93 && y >= 37 && y < 77 ? fill : background;
        }
    }
    ege_test::checkPixels("viewport rotated and scaled physical fill", image, expected);
    ege_drawpath(&box, image);
    checkPixel(image, 63, 57, fill);
    checkPixel(image, 33, 57, lineColor);
    checkPixel(image, 23, 57, background);
    // The four-unit world pen becomes 12 device pixels across vertical edges
    // and eight across horizontal edges. Stay away from the raster boundary.
    checkPixel(image, 28, 57, lineColor);
    checkPixel(image, 26, 57, background);
    checkPixel(image, 63, 34, lineColor);
    checkPixel(image, 63, 32, background);
    EGE_CHECK(ege_path_inpath(&box, 63, 57, image));
    EGE_CHECK(!ege_path_inpath(&box, 23, 57, image));
    EGE_CHECK(ege_path_instroke(&box, 33, 57, image));
    EGE_CHECK(!ege_path_instroke(&box, 63, 57, image));
    EGE_CHECK(ege_path_instroke(&box, 28, 57, image));
    EGE_CHECK(!ege_path_instroke(&box, 26, 57, image));
    EGE_CHECK(ege_path_instroke(&box, 63, 34, image));
    EGE_CHECK(!ege_path_instroke(&box, 63, 32, image));
    EGE_CHECK(!ege_path_inpath(&box, 10, 10, image));
    EGE_CHECK(!ege_path_instroke(&box, 0, 10, image));
    EGE_CHECK(ege_path_inpath(&box, 10, 10));
    EGE_CHECK(ege_path_instroke(&box, 0, 10));
    checkBounds("hit tests preserve path", ege_path_getbounds(&box), 0, 0, 20, 20);
}

void testFigures()
{
    const ege_point triangle[] = {{4, 6}, {28, 6}, {16, 26}};
    ege_path        path;
    ege_path_addpolyline(&path, 3, triangle);
    ege_path_close(&path);
    ege_path_start(&path);
    ege_path_addline(&path, 40, 6, 64, 6);
    ege_path_addline(&path, 64, 6, 52, 26);
    ege_path_closeall(&path);

    // GDI+ stores a start followed by line vertices. Bit 7 closes each triangle.
    const unsigned char expected[] = {0, 1, 0x81, 0, 1, 0x81};
    ege_point           points[6]  = {};
    unsigned char       types[6]   = {};
    if (!EGE_CHECK_EQ(ege_path_pointcount(&path), 6) || !EGE_CHECK(ege_path_getpathpoints(&path, points) == points) ||
        !EGE_CHECK(ege_path_getpathtypes(&path, types) == types))
    {
        return;
    }
    for (int i = 0; i < 6; ++i) {
        EGE_CHECK_EQ(points[i].x, triangle[i % 3].x + (i >= 3 ? 36 : 0));
        EGE_CHECK_EQ(points[i].y, triangle[i % 3].y);
        EGE_CHECK_EQ(int(types[i]), int(expected[i]));
    }
    std::unique_ptr<ege_path, decltype(&ege_path_destroy)> copy(
        ege_path_createfrom(points, types, 6), ege_path_destroy);
    if (!EGE_CHECK(copy != nullptr)) {
        return;
    }
    points[0].x = -100;
    types[2]    = 1;
    ege_path_reset(&path);
    EGE_CHECK(ege_path_inpath(copy.get(), 16, 12));
    EGE_CHECK(ege_path_inpath(copy.get(), 52, 12));
    EGE_CHECK(!ege_path_inpath(copy.get(), 34, 12));
    ege_path_reverse(copy.get());
    checkBounds("reversed triangles", ege_path_getbounds(copy.get()), 4, 6, 60, 20);
    EGE_CHECK(ege_path_inpath(copy.get(), 16, 12));
    EGE_CHECK(ege_path_inpath(copy.get(), 52, 12));
}

void testJoinsAndStrokes(PIMAGE image)
{
    ege_path right;
    ege_path_addline(&right, 40, 12, 60, 12);
    for (bool connect : {false, true}) {
        ege_path joined;
        ege_path_addline(&joined, 8, 12, 20, 12);
        ege_path_addpath(&joined, &right, connect);
        EGE_CHECK_EQ(ege_path_instroke(&joined, 30, 12), connect);
        EGE_CHECK(!ege_path_instroke(&joined, 30, 20));
        checkLast(joined, 60, 12);
        ege_path_reverse(&joined);
        checkLast(joined, 8, 12);
        clear(image);
        ege_drawpath(&joined, image);
        checkPixel(image, 14, 12, lineColor);
        checkPixel(image, 30, 12, connect ? lineColor : background);
        checkPixel(image, 50, 12, lineColor);
        checkPixel(image, 14, 17, background);
        checkLast(right, 60, 12);
        EGE_CHECK_EQ(ege_path_pointcount(&right), 2);
    }
    // A pen-aware GDI+ bounding box may include padding for joins and caps.
    const auto stroke = ege_path_getbounds(&right, nullptr, image);
    EGE_CHECK(stroke.x <= 40 && stroke.x + stroke.w >= 60);
    EGE_CHECK(stroke.y <= 10 && stroke.y + stroke.h >= 14);
    checkBounds(
        "translated stroke", ege_path_getbounds(&right, &shift, image), stroke.x + 6, stroke.y + 4, stroke.w, stroke.h);
    for (bool translated : {false, true}) {
        ege_path band(right);
        if (translated) {
            ege_path_widen(&band, 6, &shift, 0.2f);
        } else {
            ege_path_widen(&band, 6);
        }
        const int x = translated ? 46 : 40, y = translated ? 16 : 12;
        checkBounds("widened line", ege_path_getbounds(&band), x, y - 3, 20, 6);
        EGE_CHECK(ege_path_inpath(&band, x + 10, y + 2));
        EGE_CHECK(!ege_path_inpath(&band, x + 10, y + 5));
    }
    checkBounds("source line", ege_path_getbounds(&right), 40, 12, 20, 0);
}

void testFillRulesAndOffsets(PIMAGE image)
{
    ege_path rings;
    ege_path_addrect(&rings, 4, 4, 32, 24);
    ege_path_addrect(&rings, 12, 10, 16, 12);
    for (auto rule : {FILLMODE_ALTERNATE, FILLMODE_WINDING, FILLMODE_DEFAULT}) {
        const bool solid = rule == FILLMODE_WINDING;
        ege_path_setfillmode(&rings, rule);
        EGE_CHECK_EQ(ege_path_inpath(&rings, 20, 16), solid);
        clear(image);
        ege_fillpath(&rings, 8, 16, image);
        const color_t* pixels      = getbuffer(image);
        int            differences = 0;
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const bool    inside   = x >= 12 && x < 44 && y >= 20 && y < 44;
                const bool    hole     = x >= 20 && x < 36 && y >= 26 && y < 38;
                const color_t expected = inside && (solid || !hole) ? fill : background;
                if (pixels[y * width + x] != expected && ++differences == 1) {
                    std::cerr << "fill mode " << int(rule) << " at (" << x << ',' << y << ") expected=" << expected
                              << " actual=" << pixels[y * width + x] << '\n';
                }
            }
        }
        EGE_CHECK_EQ(differences, 0);
        ege_drawpath(&rings, 8, 16, image);
        checkPixel(image, 12, 32, lineColor);
        checkPixel(image, 20, 32, lineColor);
        checkPixel(image, 28, 32, solid ? fill : background);
        checkPixel(image, 4, 16, background);
        const auto origin = ege_transform_calc(0, 0, image);
        EGE_CHECK_EQ(origin.x, 0);
        EGE_CHECK_EQ(origin.y, 0);
        checkBounds("offset draws preserve path", ege_path_getbounds(&rings), 4, 4, 32, 24);
    }
}

void testCurves(PIMAGE image)
{
    const ege_point controls[] = {{8, 36}, {8, 4}, {40, 4}, {40, 36}};
    const ege_point square[]   = {{8, 8}, {40, 8}, {40, 40}, {8, 40}};
    for (bool explicitOptions : {false, true}) {
        ege_path arch, open, closed;
        if (explicitOptions) {
            ege_path_addbezier(&arch, 4, controls);
            ege_path_addcurve(&open, 4, square, 0.25f);
            ege_path_addclosedcurve(&closed, 4, square, 0.25f);
        } else {
            ege_path_addbezier(&arch, 8, 36, 8, 4, 40, 4, 40, 36);
            ege_path_addcurve(&open, 4, square);
            ege_path_addclosedcurve(&closed, 4, square);
        }
        checkLast(open, 8, 40);
        EGE_CHECK(ege_path_pointcount(&open) > 4);
        EGE_CHECK(ege_path_inpath(&closed, 24, 24));
        EGE_CHECK(!ege_path_inpath(&closed, 60, 50));
        // At t=1/2 the cubic weights are 1:3:3:1.
        clear(image);
        ege_drawpath(&arch, image);
        checkPixel(image, 24, 12, lineColor);
        checkPixel(image, 24, 4, background);
        checkPixel(image, 24, 24, background);
        EGE_CHECK_EQ(ege_path_pointcount(&arch), 4);
        if (explicitOptions) {
            ege_path_flatten(&arch, &shift, 0.1f);
            checkLast(arch, 46, 40);
        } else {
            ege_path_flatten(&arch);
            checkLast(arch, 40, 36);
        }
        const int                        count = ege_path_pointcount(&arch);
        std::unique_ptr<ege_point[]>     data(ege_path_getpathpoints(&arch));
        std::unique_ptr<unsigned char[]> kinds(ege_path_getpathtypes(&arch));
        if (!EGE_CHECK(count > 4 && data && kinds)) {
            continue;
        }
        EGE_CHECK_EQ(data[0].x, explicitOptions ? 14 : 8);
        EGE_CHECK_EQ(data[0].y, explicitOptions ? 40 : 36);
        for (int i = 1; i < count; ++i) {
            EGE_CHECK_EQ(int(kinds[i]), 1);
            EGE_CHECK(data[i].x >= data[i - 1].x);
        }
    }
}

void testTransformedClip(PIMAGE image)
{
    // The path is offset to [6,16) x [4,10) before applying the image matrix.
    ege_path box;
    ege_path_addrect(&box, 2, 3, 10, 6);
    setviewport(0, 0, 24, 28, 1, image);

    const struct
    {
        const char*          name;
        ege_transform_matrix matrix;
        int                  left, top, right, bottom;
    } cases[] = {{"quarter turn and nonuniform scale", {0, 2, -3, 0, 26, 4}, 0, 16, 14, 28},
        {"horizontal reflection", {-2, 0, 0, 3, 40, -15}, 8, 0, 24, 15},
        {"edge contact", {1, 0, 0, 1, 18, 0}, 0, 0, 0, 0}, {"one visible column", {1, 0, 0, 1, 17, 0}, 23, 4, 24, 10}};

    for (const auto& sample : cases) {
        clear(image);
        ege_set_transform(&sample.matrix, image);
        ege_fillpath(&box, 4, 1, image);
        color_t expected[height][width];
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                expected[y][x] =
                    (x >= sample.left && y >= sample.top && x < sample.right && y < sample.bottom) ? fill : background;
            }
        }
        ege_test::checkPixels(sample.name, image, expected);
        const auto origin = ege_transform_calc(0, 0, image);
        EGE_CHECK_EQ(origin.x, sample.matrix.m31);
        EGE_CHECK_EQ(origin.y, sample.matrix.m32);
        checkBounds("source path preserved", ege_path_getbounds(&box), 2, 3, 10, 6);
    }
    ege_transform_reset(image);
    setviewport(0, 0, width, height, 1, image);
}

void testEmptyPath(PIMAGE image)
{
    clear(image);
    ege_path empty;
    ege_path_addtext(&empty, 1, 2, L"ignored", 16, 0, L"Arial", 0);
    EGE_CHECK_EQ(ege_path_pointcount(&empty), 0);
    EGE_CHECK(!ege_path_inpath(&empty, 0, 0));
    EGE_CHECK(!ege_path_instroke(&empty, 0, 0, image));
    ege_fillpath(&empty, image);
    ege_drawpath(&empty, 4, 8, image);
    ege_path_addrect(&empty, 10, 10, 0, 12);
    ege_fillpath(&empty, image);
    const auto* pixels = getbuffer(image);
    EGE_CHECK(std::count(pixels, pixels + width * height, background) == width * height);
    ege_path_reset(&empty);
    ege_path_addrect(&empty, 1, 2, 4, 8);
    ege_fillpath(&empty, image);
    checkPixel(image, 2, 3, fill);
}

void testGlyphOutlines(PIMAGE image)
{
    // Compare the same ASCII glyph through both interfaces without a font-specific golden image.
    ege_path narrow, wide;
    ege_path_addtext(&narrow, 6, 6, "AX", 32, 1, "Arial", FONTSTYLE_BOLD);
    ege_path_addtext(&wide, 6, 6, L"A", 32, -1, L"Arial", FONTSTYLE_BOLD);
    if (!EGE_CHECK(ege_path_pointcount(&narrow) > 0) ||
        !EGE_CHECK_EQ(ege_path_pointcount(&narrow), ege_path_pointcount(&wide)))
    {
        return;
    }
    clear(image);
    ege_fillpath(&narrow, image);
    const auto                 pixels = getbuffer(image);
    const std::vector<color_t> result(pixels, pixels + width * height);
    EGE_CHECK(std::count(result.begin(), result.end(), fill) > 0);
    checkPixel(image, 60, 20, background);
    clear(image);
    ege_fillpath(&wide, image);
    EGE_CHECK(std::equal(result.begin(), result.end(), getbuffer(image)));
}

void testShapesAndWarp(PIMAGE image)
{
    ege_path shapes;
    ege_path_addcircle(&shapes, 14, 14, 10);
    ege_path_addellipse(&shapes, 36, 4, 32, 16);
    ege_path_addpie(&shapes, 4, 28, 28, 28, 0, 90);
    ege_path_addarc(&shapes, 40, 28, 24, 24, 0, 180);
    clear(image);
    ege_fillpath(&shapes, image);
    checkPixel(image, 14, 14, fill);
    checkPixel(image, 6, 6, background);
    checkPixel(image, 52, 12, fill);
    checkPixel(image, 52, 23, background);
    checkPixel(image, 23, 47, fill);
    checkPixel(image, 13, 47, background);
    checkPixel(image, 52, 46, fill);
    checkPixel(image, 52, 34, background);

    const ege_point corners[] = {{0, 0}, {20, 0}, {20, 12}, {0, 12}};
    const ege_rect  source    = {0, 0, 20, 12};
    const ege_point target[]  = {{8, 10}, {48, 10}, {8, 34}, {48, 34}};
    for (bool transformed : {false, true}) {
        ege_path box;
        ege_path_addpolygon(&box, 4, corners);
        ege_path_warp(&box, target, 2, &source);
        checkBounds("invalid warp leaves polygon", ege_path_getbounds(&box), 0, 0, 20, 12);
        if (transformed) {
            // Translation commutes with the explicit shift in either operation order.
            const ege_point translated[] = {{20, 12}, {40, 12}, {20, 24}, {40, 24}};
            ege_path_warp(&box, translated, 4, &source, &shift, 0.25f);
            checkBounds("four-point warp and shift", ege_path_getbounds(&box), 26, 16, 20, 12);
            ege_path_outline(&box, &shift, 0.25f);
            checkBounds("translated outline", ege_path_getbounds(&box), 32, 20, 20, 12);
        } else {
            ege_path_warp(&box, target, 3, &source);
            ege_path_outline(&box);
            checkBounds("three-point warp", ege_path_getbounds(&box), 8, 10, 40, 24);
        }
        clear(image);
        ege_fillpath(&box, image);
        checkPixel(image, 36, 28, fill);
        checkPixel(image, 14, 14, transformed ? background : fill);
        checkPixel(image, 50, 28, transformed ? fill : background);
    }
}

} // namespace

int main()
{
    ege_test::Image canvas(width, height);
    const auto      image = canvas.value;
    if (!ege_test::checkedBuffer("path drawing", image, width, height)) {
        return ege_test::finish("api.path_drawing");
    }
    ege_enable_aa(false, image);
    setfillcolor(fill, image);
    setlinecolor(lineColor, image);
    setlinestyle(SOLID_LINE, 0, 4, image);
    setlinewidth(4.0f, image);
    setlinecap(LINECAP_FLAT, image);
    setlinejoin(LINEJOIN_ROUND, image);
    testFigures();
    testJoinsAndStrokes(image);
    testFillRulesAndOffsets(image);
    testCurves(image);
    testShapesAndWarp(image);
    testGlyphOutlines(image);
    testTransformedClip(image);
    testEmptyPath(image);
    testRotatedDeviceHits();
    return ege_test::finish("api.path_drawing");
}
