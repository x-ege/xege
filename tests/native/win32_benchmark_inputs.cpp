#include "../test_framework.h"
#include "../image_generator.h"
#include "../common/test_support.h"

#include <algorithm>

namespace
{

void checkPatterns()
{
    using G         = ImageGenerator;
    const int width = 48, height = 32;
    G::setSeed(101);
    ege_test::Image target(width, height);
    if (!EGE_CHECK(target.value != nullptr)) {
        return;
    }
    const color_t start = EGERGB(11, 47, 73);
    const color_t end   = EGERGB(244, 208, 182);
    for (auto type :
        {G::SOLID_COLOR, G::GRADIENT, G::RANDOM_NOISE, G::CHECKERBOARD, G::STRIPES, G::CIRCLES, G::COMPLEX_PATTERN})
    {
        PIMAGE expected = nullptr;
        switch (type) {
        case G::SOLID_COLOR:
            expected = G::createSolidImage(width, height, start);
            break;
        case G::GRADIENT:
            expected = G::createGradientImage(width, height, start, end);
            break;
        case G::RANDOM_NOISE:
            expected = G::createNoiseImage(width, height);
            break;
        case G::CHECKERBOARD:
            expected = G::createCheckerboardImage(width, height, 16, start, WHITE);
            break;
        case G::STRIPES:
            expected = G::createStripesImage(width, height, 8, true, start, WHITE);
            break;
        case G::CIRCLES:
            expected = G::createCirclesImage(width, height);
            break;
        case G::COMPLEX_PATTERN:
            expected = G::createComplexPatternImage(width, height);
            break;
        }
        PIMAGE created = G::createImage(width, height, type, start);
        if (!EGE_CHECK(expected && created && getbuffer(expected) && getbuffer(created) && getbuffer(target.value))) {
            if (created) {
                delimage(created);
            }
            if (expected) {
                delimage(expected);
            }
            return;
        }
        std::fill_n(getbuffer(target.value), width * height, EGERGB(4, 5, 6));
        G::fillImagePattern(target.value, type, start);
        const color_t* first = getbuffer(expected);
        if (!EGE_CHECK(std::equal(first, first + width * height, getbuffer(created)))) {
            std::fprintf(stderr, "createImage pattern %d differs\n", int(type));
        }
        if (!EGE_CHECK(std::equal(first, first + width * height, getbuffer(target.value)))) {
            std::fprintf(stderr, "fillImagePattern pattern %d differs\n", int(type));
        }
        if (type == G::CHECKERBOARD) {
            EGE_CHECK_EQ(first[0], start);
            EGE_CHECK_EQ(first[16], static_cast<color_t>(WHITE));
            EGE_CHECK_EQ(first[16 * width + 16], start);
        }
        delimage(created);
        delimage(expected);
    }
}

} // namespace

int main()
{
    TestFramework framework;
    if (!EGE_CHECK(framework.initialize(160, 100))) {
        return 1;
    }
    EGE_CHECK(!IsWindowVisible(getHWnd()));
    EGE_CHECK(framework.hideWindow());
    EGE_CHECK(framework.showWindow());
    EGE_CHECK(IsWindowVisible(getHWnd()));
    EGE_CHECK(framework.showWindow());
    EGE_CHECK(framework.hideWindow());
    EGE_CHECK(!IsWindowVisible(getHWnd()));
    EGE_CHECK(framework.hideWindow());
    EGE_CHECK(framework.setResolution(96, 64));
    EGE_CHECK(!IsWindowVisible(getHWnd()));
    EGE_CHECK(framework.hideWindow());
    checkPatterns();
    framework.cleanup();
    return ege_test::finish("Win32 benchmark inputs");
}
