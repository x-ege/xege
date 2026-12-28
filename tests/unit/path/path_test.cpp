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

} // namespace

int main()
{
    testTransformsAndImageIsolation();
    testPathCopiesBoundsAndLifetime();
    testViewportHitAndPhysicalFill();
    return ege_test::finish("api.path");
}
