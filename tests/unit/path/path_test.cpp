#include "test_support.h"

#include <algorithm>
#include <cmath>
#include <memory>

namespace
{

const ege::color_t                                                     kBackground = EGERGB(7, 11, 19);
const ege::color_t                                                     kFill       = EGERGB(46, 204, 113);
const ege::ege_transform_matrix                                        kIdentity = {1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f};
typedef std::unique_ptr<ege::ege_path, void (*)(const ege::ege_path*)> PathPtr;

void checkNear(const char* input, const char* component, float actual, float expected)
{
    if (std::isfinite(actual) && std::abs(actual - expected) <= 0.01f) {
        return;
    }
    std::cerr << input << ' ' << component << " expected=" << expected << " actual=" << actual
              << " absolute tolerance=0.01\n";
    ++ege_test::failures();
}

void checkPoint(const char* input, ege::ege_point actual, float x, float y)
{
    checkNear(input, "x", actual.x, x);
    checkNear(input, "y", actual.y, y);
}

void checkBounds(const char* input, ege::ege_rect actual, float x, float y, float width, float height)
{
    checkNear(input, "x", actual.x, x);
    checkNear(input, "y", actual.y, y);
    checkNear(input, "width", actual.w, width);
    checkNear(input, "height", actual.h, height);
}

void checkMatrix(const char* input, ege::PIMAGE image, const ege::ege_transform_matrix& expected)
{
    ege::ege_transform_matrix actual = {};
    ege::ege_get_transform(&actual, image);
    checkNear(input, "m11", actual.m11, expected.m11);
    checkNear(input, "m12", actual.m12, expected.m12);
    checkNear(input, "m21", actual.m21, expected.m21);
    checkNear(input, "m22", actual.m22, expected.m22);
    checkNear(input, "m31", actual.m31, expected.m31);
    checkNear(input, "m32", actual.m32, expected.m32);
}

bool prepare(ege::PIMAGE image, int width, int height)
{
    if (!ege_test::checkedBuffer("path canvas", image, width, height)) {
        return false;
    }
    std::fill_n(ege::getbuffer(image), width * height, kBackground);
    ege::ege_enable_aa(false, image);
    ege::setfillcolor(kFill, image);
    return true;
}

void checkFill(const char* input, ege::PCIMAGE image, int width, int height, int left, int top, int right, int bottom,
    bool saveSample = false)
{
    const ege::color_t* pixels = ege_test::checkedBuffer(input, image, width, height);
    if (!pixels) {
        return;
    }
    const auto contains    = [&](int x, int y) { return x >= left && x < right && y >= top && y < bottom; };
    int        differences = 0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const bool         inside   = contains(x, y);
            const ege::color_t mask     = inside ? 0x00ffffffU : 0xffffffffU;
            const ege::color_t expected = (inside ? kFill : kBackground) & mask;
            const ege::color_t actual   = pixels[y * width + x] & mask;
            if (actual != expected && ++differences == 1) {
                std::cerr << input << " physical=(" << x << ',' << y << ") expected=0x" << std::hex << expected
                          << " actual=0x" << actual << std::dec << '\n';
            }
        }
    }
    EGE_CHECK_EQ(differences, 0);
    if (saveSample) {
        ege_test::saveComparison(
            "path", image, width, height, [&](int x, int y) { return contains(x, y) ? kFill : kBackground; });
    }
}

void testTransformsAndImageIsolation()
{
    ege_test::Image first(80, 60);
    ege_test::Image second(80, 60);
    if (!prepare(first.value, 80, 60) || !prepare(second.value, 80, 60)) {
        return;
    }
    checkMatrix("new image A", first.value, kIdentity);
    checkMatrix("new image B", second.value, kIdentity);

    ege::ege_transform_translate(20.0f, 10.0f, first.value);
    checkPoint("A translate(20,10) point(2,3)", ege::ege_transform_calc(2.0f, 3.0f, first.value), 22.0f, 13.0f);
    const ege::ege_point input = {2.0f, 3.0f};
    checkPoint("B unaffected by A translation", ege::ege_transform_calc(input, second.value), 2.0f, 3.0f);

    ege::ege_path rectangle;
    ege::ege_path_addrect(&rectangle, 0.0f, 0.0f, 10.0f, 10.0f);
    ege::ege_fillpath(&rectangle, first.value);
    checkFill("A translated path", first.value, 80, 60, 20, 10, 30, 20);
    checkFill("B unaffected by A fill", second.value, 80, 60, 0, 0, 0, 0);

    ege::ege_transform_reset(first.value);
    checkMatrix("A reset after translation", first.value, kIdentity);
    checkPoint("A reset point(2,3)", ege::ege_transform_calc(input, first.value), 2.0f, 3.0f);
    ege::ege_transform_rotate(90.0f, first.value);
    checkPoint("A rotate 90 degrees point(1,0)", ege::ege_transform_calc(1.0f, 0.0f, first.value), 0.0f, 1.0f);
    ege::ege_transform_translate(10.0f, 0.0f, first.value);
    checkPoint("A rotate then translate origin", ege::ege_transform_calc(0.0f, 0.0f, first.value), 0.0f, 10.0f);
    checkPoint("A rotate then translate point(2,3)", ege::ege_transform_calc(input, first.value), -3.0f, 12.0f);

    ege::ege_transform_reset(first.value);
    ege::ege_transform_scale(2.0f, 3.0f, first.value);
    checkPoint("A scale(2,3) point(2,3)", ege::ege_transform_calc(input, first.value), 4.0f, 9.0f);
    ege::ege_transform_reset(first.value);
    ege::ege_transform_translate(20.0f, 10.0f, first.value);
    ege::ege_transform_rotate(90.0f, first.value);
    ege::ege_transform_scale(2.0f, 3.0f, first.value);
    const ege::ege_transform_matrix combined = {0.0f, 2.0f, -3.0f, 0.0f, 20.0f, 10.0f};
    checkMatrix("A translate then rotate then scale", first.value, combined);
    checkPoint("A combined point(2,3)", ege::ege_transform_calc(input, first.value), 11.0f, 14.0f);

    const ege::ege_transform_matrix explicitMatrix = {1.5f, 0.25f, -0.5f, 2.0f, 7.0f, 9.0f};
    ege::ege_set_transform(&explicitMatrix, first.value);
    checkMatrix("A explicit matrix round trip", first.value, explicitMatrix);
    ege::ege_set_transform(nullptr, first.value);
    ege::ege_get_transform(nullptr, first.value);
    checkPoint("A null matrix preserves point(2,3)", ege::ege_transform_calc(input, first.value), 8.5f, 15.5f);
    checkMatrix("B unchanged after A matrix updates", second.value, kIdentity);
    ege::ege_transform_translate(-4.0f, 6.0f, second.value);
    ege::ege_transform_reset(first.value);
    checkMatrix("A final reset", first.value, kIdentity);
    checkPoint("B survives A reset", ege::ege_transform_calc(input, second.value), -2.0f, 9.0f);
}

void testPathCopiesBoundsAndLifetime()
{
    PathPtr original(ege::ege_path_create(), ege::ege_path_destroy);
    if (!EGE_CHECK(original != nullptr)) {
        return;
    }
    EGE_CHECK_EQ(ege::ege_path_pointcount(original.get()), 0);
    ege::ege_path_addrect(original.get(), 10.0f, 12.0f, 30.0f, 20.0f);
    const int pointCount = ege::ege_path_pointcount(original.get());
    EGE_CHECK(pointCount >= 4);
    checkBounds("original rectangle", ege::ege_path_getbounds(original.get()), 10.0f, 12.0f, 30.0f, 20.0f);
    EGE_CHECK_EQ(ege::ege_path_inpath(original.get(), 20.0f, 20.0f), true);
    EGE_CHECK_EQ(ege::ege_path_inpath(original.get(), 2.0f, 2.0f), false);

    PathPtr clone(ege::ege_path_clone(original.get()), ege::ege_path_destroy);
    if (!EGE_CHECK(clone != nullptr)) {
        return;
    }
    ege::ege_path copied(*original);
    ege::ege_path assigned;
    ege::ege_path_addrect(&assigned, -50.0f, -50.0f, 2.0f, 2.0f);
    assigned = *original;
    EGE_CHECK_EQ(ege::ege_path_pointcount(clone.get()), pointCount);
    EGE_CHECK_EQ(ege::ege_path_pointcount(&copied), pointCount);
    EGE_CHECK_EQ(ege::ege_path_pointcount(&assigned), pointCount);

    const ege::ege_transform_matrix shift = {1.0f, 0.0f, 0.0f, 1.0f, 5.0f, 7.0f};
    checkBounds(
        "nonmutating shifted bounds", ege::ege_path_getbounds(original.get(), &shift), 15.0f, 19.0f, 30.0f, 20.0f);
    ege::ege_path_transform(clone.get(), &shift);
    checkBounds("translated clone", ege::ege_path_getbounds(clone.get()), 15.0f, 19.0f, 30.0f, 20.0f);
    const ege::ege_transform_matrix scale = {2.0f, 0.0f, 0.0f, 3.0f, 0.0f, 0.0f};
    ege::ege_path_transform(&copied, &scale);
    checkBounds("scaled copy", ege::ege_path_getbounds(&copied), 20.0f, 36.0f, 60.0f, 60.0f);
    const ege::ege_transform_matrix rotate = {0.0f, 1.0f, -1.0f, 0.0f, 0.0f, 0.0f};
    ege::ege_path_transform(&assigned, &rotate);
    checkBounds("rotated assignment", ege::ege_path_getbounds(&assigned), -32.0f, 10.0f, 20.0f, 30.0f);
    checkBounds(
        "original survives copy transforms", ege::ege_path_getbounds(original.get()), 10.0f, 12.0f, 30.0f, 20.0f);

    ege::ege_path_reset(original.get());
    EGE_CHECK_EQ(ege::ege_path_pointcount(original.get()), 0);
    EGE_CHECK_EQ(ege::ege_path_inpath(original.get(), 20.0f, 20.0f), false);
    ege::ege_path_addrect(original.get(), -5.0f, -6.0f, 4.0f, 3.0f);
    checkBounds("original reused after reset", ege::ege_path_getbounds(original.get()), -5.0f, -6.0f, 4.0f, 3.0f);
    original.reset();
    checkBounds(
        "clone survives original destruction", ege::ege_path_getbounds(clone.get()), 15.0f, 19.0f, 30.0f, 20.0f);
    EGE_CHECK_EQ(ege::ege_path_inpath(clone.get(), 20.0f, 25.0f), true);
    ege::ege_path_reset(clone.get());
    EGE_CHECK_EQ(ege::ege_path_pointcount(clone.get()), 0);
    clone.reset();
    checkBounds("copy survives clone destruction", ege::ege_path_getbounds(&copied), 20.0f, 36.0f, 60.0f, 60.0f);
    EGE_CHECK_EQ(ege::ege_path_inpath(&copied, 40.0f, 60.0f), true);
    checkBounds(
        "assignment survives clone destruction", ege::ege_path_getbounds(&assigned), -32.0f, 10.0f, 20.0f, 30.0f);
    EGE_CHECK_EQ(ege::ege_path_inpath(&assigned, -20.0f, 20.0f), true);
}

void testViewportHitAndPhysicalFill()
{
    ege_test::Image image(100, 80);
    if (!prepare(image.value, 100, 80)) {
        return;
    }
    ege::ege_path rectangle;
    ege::ege_path_addrect(&rectangle, 0.0f, 0.0f, 20.0f, 20.0f);
    ege::setviewport(20, 15, 100, 80, 1, image.value);
    ege::ege_transform_translate(10.0f, 5.0f, image.value);
    ege::setlinestyle(ege::SOLID_LINE, 0, 4, image.value);
    ege::setlinewidth(4.0f, image.value);
    ege::setlinecap(ege::LINECAP_FLAT, image.value);
    ege_test::checkViewport("path viewport", image.value, 20, 15, 100, 80, 1);
    EGE_CHECK_EQ(ege::ege_path_inpath(&rectangle, 10.0f, 10.0f), true);
    EGE_CHECK_EQ(ege::ege_path_inpath(&rectangle, 40.0f, 30.0f), false);
    EGE_CHECK_EQ(ege::ege_path_inpath(&rectangle, 40.0f, 30.0f, image.value), true);
    EGE_CHECK_EQ(ege::ege_path_inpath(&rectangle, 20.0f, 10.0f, image.value), false);
    EGE_CHECK_EQ(ege::ege_path_inpath(&rectangle, 10.0f, 10.0f, image.value), false);
    EGE_CHECK_EQ(ege::ege_path_instroke(&rectangle, 30.0f, 30.0f, image.value), true);
    EGE_CHECK_EQ(ege::ege_path_instroke(&rectangle, 40.0f, 30.0f, image.value), false);
    EGE_CHECK_EQ(ege::ege_path_instroke(&rectangle, 0.0f, 10.0f, image.value), false);
    EGE_CHECK_EQ(ege::ege_path_instroke(&rectangle, 0.0f, 10.0f), true);
    EGE_CHECK_EQ(ege::ege_path_instroke(&rectangle, 30.0f, 30.0f), false);
    ege::ege_fillpath(&rectangle, image.value);

    checkFill("viewport(20,15) plus translate(10,5)", image.value, 100, 80, 30, 20, 50, 40, true);
    checkBounds(
        "drawing leaves path coordinates unchanged", ege::ege_path_getbounds(&rectangle), 0.0f, 0.0f, 20.0f, 20.0f);
}

void testViewportMatricesAndReset()
{
    ege_test::Image image(120, 100);
    if (!prepare(image.value, 120, 100)) {
        return;
    }
    const auto    target = image.value;
    ege::ege_path box;
    ege::ege_path_addrect(&box, 0, 0, 20, 20);
    ege::setviewport(20, 15, 120, 100, 1, target);
    ege::ege_transform_rotate(90, target);
    ege::ege_transform_translate(80, -220, target);
    checkPoint("viewport-local rotated point", ege::ege_transform_calc(25, 27, target), 193, 105);
    checkMatrix("viewport-local rotated matrix", target, {0, 1, -1, 0, 220, 80});
    ege::ege_transform_reset(target);
    checkMatrix("reset retains viewport", target, kIdentity);
    checkPoint("reset local point", ege::ege_transform_calc(ege::ege_point{2, 3}, target), 2, 3);
    ege_test::checkViewport("reset retains clip", target, 20, 15, 120, 100, 1);
    ege::ege_fillpath(&box, target);
    checkFill("reset physical viewport fill", target, 120, 100, 20, 15, 40, 35);

    const ege::ege_transform_matrix world = {2, 0, 0, 3, 10, 5};
    ege::ege_set_transform(&world, target);
    checkMatrix("explicit viewport-local matrix", target, world);
    checkPoint("explicit viewport-local point", ege::ege_transform_calc(2, 3, target), 14, 14);
    std::fill_n(ege::getbuffer(target), 120 * 100, kBackground);
    ege::ege_fillpath(&box, target);
    checkFill("explicit matrix physical fill", target, 120, 100, 30, 20, 70, 80);
    EGE_CHECK(ege::ege_path_inpath(&box, 60, 70, target));
    EGE_CHECK(!ege::ege_path_inpath(&box, 15, 10, target));

    ege::setviewport(3, 7, 120, 100, 0, target);
    checkMatrix("viewport switch preserves world matrix", target, world);
    ege::ege_transform_matrix saved = {};
    ege::ege_get_transform(&saved, target);
    ege::ege_transform_reset(target);
    checkMatrix("reset after viewport switch", target, kIdentity);
    ege_test::checkViewport("reset retains disabled clip", target, 3, 7, 120, 100, 0);
    std::fill_n(ege::getbuffer(target), 120 * 100, kBackground);
    ege::ege_fillpath(&box, target);
    checkFill("unclipped reset retains viewport origin", target, 120, 100, 3, 7, 23, 27);
    ege::ege_set_transform(&saved, target);
    checkMatrix("matrix round trip", target, world);
    checkPoint("restored viewport-local point", ege::ege_transform_calc(ege::ege_point{2, 3}, target), 14, 14);
    std::fill_n(ege::getbuffer(target), 120 * 100, kBackground);
    ege::ege_fillpath(&box, target);
    checkFill("restored matrix physical fill", target, 120, 100, 13, 12, 53, 72);
    EGE_CHECK(ege::ege_path_inpath(&box, 51, 69, target));
    EGE_CHECK(!ege::ege_path_inpath(&box, 11, 8, target));
}

void testShearedViewportSwitch()
{
    ege_test::Image image(120, 100);
    if (!prepare(image.value, 120, 100)) {
        return;
    }
    const auto    target = image.value;
    ege::ege_path box;
    ege::ege_path_addrect(&box, 0, 0, 20, 20);
    // Before the viewport offset, (x,y) maps to (2x+y+10, x/2+3y+5).
    // Set the matrix before the first viewport change to cover both orders.
    const ege::ege_transform_matrix world = {2, 0.5f, 1, 3, 10, 5};
    ege::ege_set_transform(&world, target);
    ege::ege_transform_matrix saved = {};
    ege::ege_get_transform(&saved, target);

    const struct
    {
        int left, top, clip;
        int insideX, insideY, outsideX, outsideY, edgeX, edgeY;
    } cases[] = {{20, 15, 1, 60, 55, 40, 70, 40, 50}, {3, 7, 0, 43, 47, 23, 62, 23, 42}};

    for (const auto& sample : cases) {
        ege::setviewport(sample.left, sample.top, 120, 100, sample.clip, target);
        checkMatrix("sheared matrix survives viewport switch", target, world);
        checkPoint("sheared point excludes viewport offset", ege::ege_transform_calc(2, 3, target), 17, 15);
        ege::ege_transform_reset(target);
        ege::ege_set_transform(&saved, target);
        checkMatrix("sheared matrix round trip in viewport", target, world);
        std::fill_n(ege::getbuffer(target), 120 * 100, kBackground);
        ege::ege_fillpath(&box, target);
        const auto* pixels = ege::getbuffer(target);
        EGE_CHECK_EQ(pixels[sample.insideY * 120 + sample.insideX] & 0x00ffffffU, kFill & 0x00ffffffU);
        EGE_CHECK_EQ(pixels[sample.outsideY * 120 + sample.outsideX], kBackground);
        // The outside point lies inside the transformed bounding rectangle,
        // so accepting the bounding rectangle alone would give a false hit.
        EGE_CHECK(ege::ege_path_inpath(&box, sample.insideX, sample.insideY, target));
        EGE_CHECK(!ege::ege_path_inpath(&box, sample.outsideX, sample.outsideY, target));
        EGE_CHECK(ege::ege_path_instroke(&box, sample.edgeX, sample.edgeY, target));
        EGE_CHECK(!ege::ege_path_instroke(&box, sample.insideX, sample.insideY, target));
    }
    checkBounds("sheared drawing preserves path", ege::ege_path_getbounds(&box), 0, 0, 20, 20);
}

} // namespace

int main()
{
    testTransformsAndImageIsolation();
    testPathCopiesBoundsAndLifetime();
    testViewportHitAndPhysicalFill();
    testViewportMatricesAndReset();
    testShearedViewportSwitch();
    return ege_test::finish("api.path");
}
