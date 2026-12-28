#include "test_support.h"

#include <algorithm>
#include <limits>

namespace
{

ege::color_t* checkedBuffer(const char* input, ege::PIMAGE image, int width, int height)
{
    if (!EGE_CHECK(image != nullptr) || !EGE_CHECK_EQ(ege::getwidth(image), width) ||
        !EGE_CHECK_EQ(ege::getheight(image), height))
    {
        std::cerr << input << " expected size=" << width << 'x' << height << '\n';
        return nullptr;
    }
    ege::color_t* pixels = ege::getbuffer(image);
    if (!EGE_CHECK(pixels != nullptr)) {
        std::cerr << input << " has no pixel buffer\n";
        return nullptr;
    }
    return pixels;
}

void checkSolidColor(const char* input, ege::PIMAGE image, int width, int height, ege::color_t color)
{
    const ege::color_t* pixels = checkedBuffer(input, image, width, height);
    if (!pixels) {
        return;
    }
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (!EGE_CHECK_EQ(pixels[y * width + x], color)) {
                std::cerr << input << " at (" << x << ',' << y << ")\n";
            }
        }
    }
}

void testCreation()
{
    ege::PIMAGE defaultImage = ege::newimage();
    checkSolidColor("newimage()", defaultImage, 1, 1, EGERGB(0, 0, 0));
    if (defaultImage) {
        EGE_CHECK_EQ(ege::getbkcolor(defaultImage), EGERGB(0, 0, 0));
        ege_test::checkViewport("newimage()", defaultImage, 0, 0, 1, 1, 0);
    }
    ege::delimage(defaultImage);
    ege::delimage(nullptr);

    const struct
    {
        const char* name;
        int         width, height, expectedWidth, expectedHeight;
    } samples[] = {{"newimage(0,3)", 0, 3, 1, 3}, {"newimage(5,-1)", 5, -1, 5, 1}, {"newimage(7,3)", 7, 3, 7, 3}};

    for (const auto& sample : samples) {
        ege_test::Image image(sample.width, sample.height);
        checkSolidColor(sample.name, image.value, sample.expectedWidth, sample.expectedHeight, EGERGB(0, 0, 0));
        if (image.value) {
            EGE_CHECK_EQ(ege::getbkcolor(image.value), EGERGB(0, 0, 0));
            ege_test::checkViewport(sample.name, image.value, 0, 0, sample.expectedWidth, sample.expectedHeight, 0);
        }
    }
}

void testResize(bool fast)
{
    const char*        operation  = fast ? "resize_f" : "resize";
    const ege::color_t background = EGERGB(19, 37, 73);
    const ege::color_t marker     = 0xffab12cdU;
    ege_test::Image    image(2, 2);
    ege::color_t*      pixels = checkedBuffer(operation, image.value, 2, 2);
    if (!pixels) {
        return;
    }
    ege::setbkcolor_f(background, image.value);
    pixels[3] = marker;

    const int sizes[][2] = {{5, 4}, {1, 3}, {1, 3}};
    for (const auto& size : sizes) {
        const int width = size[0], height = size[1];
        const int result = fast ? ege::resize_f(image.value, width, height) : ege::resize(image.value, width, height);
        if (!EGE_CHECK_EQ(result, ege::grOk)) {
            std::cerr << operation << " requested size=" << width << 'x' << height << '\n';
            return;
        }
        pixels = checkedBuffer(operation, image.value, width, height);
        if (!pixels) {
            return;
        }
        EGE_CHECK_EQ(ege::getbkcolor(image.value), background);
        ege_test::checkViewport(operation, image.value, 0, 0, width, height, 0);
        if (!fast) {
            checkSolidColor(operation, image.value, width, height, background);
        }
        pixels[width * height - 1] = marker;
        EGE_CHECK_EQ(ege::getpixel(width - 1, height - 1, image.value), marker);
        const ege::color_t* readback = ege::getbuffer(static_cast<ege::PCIMAGE>(image.value));
        if (!EGE_CHECK(readback != nullptr)) {
            return;
        }
        EGE_CHECK_EQ(readback[width * height - 1], marker);
    }
}

void testResizeResetsCustomViewport(bool fast)
{
    const char*     operation = fast ? "resize_f" : "resize";
    ege_test::Image image(6, 5);
    if (!checkedBuffer(operation, image.value, 6, 5)) {
        return;
    }
    ege::setviewport(1, 1, 5, 4, 1, image.value);
    if (!ege_test::checkViewport("setup", image.value, 1, 1, 5, 4, 1)) {
        return;
    }
    const int result = fast ? ege::resize_f(image.value, 8, 7) : ege::resize(image.value, 8, 7);
    if (!EGE_CHECK_EQ(result, ege::grOk)) {
        std::cerr << operation << " custom viewport requested size=8x7\n";
        return;
    }
    if (!checkedBuffer(operation, image.value, 8, 7)) {
        return;
    }
    ege_test::checkViewport(operation, image.value, 0, 0, 8, 7, 0);
    if (!fast) {
        // Draw through the viewport left by resize so a stale origin or clip is visible.
        const auto color = [](int x, int y) { return (x + y) % 2 ? EGERGB(42, 190, 171) : EGERGB(45, 85, 145); };
        for (int y = 0; y < 7; ++y) {
            for (int x = 0; x < 8; ++x) {
                ege::putpixel(x, y, color(x, y), image.value);
            }
        }
        ege_test::saveComparison("image", image.value, 8, 7, color);
    }
}

void testCustomViewportShrink(bool fast, int clip)
{
    const char*        operation  = fast ? "resize_f custom viewport shrink" : "resize custom viewport shrink";
    const ege::color_t background = EGERGB(29, 43, 71);
    ege_test::Image    image(6, 5);
    if (!checkedBuffer(operation, image.value, 6, 5)) {
        return;
    }
    ege::setbkcolor_f(background, image.value);
    ege::setviewport(2, 1, 5, 4, clip, image.value);
    ege_test::checkViewport("before shrinking", image.value, 2, 1, 5, 4, clip);
    EGE_CHECK_EQ(fast ? ege::resize_f(image.value, 3, 2) : ege::resize(image.value, 3, 2), ege::grOk);
    auto* pixels = checkedBuffer(operation, image.value, 3, 2);
    if (!pixels) {
        return;
    }
    ege_test::checkViewport(operation, image.value, 0, 0, 3, 2, 0);
    EGE_CHECK_EQ(ege::getbkcolor(image.value), background);
    if (!fast) {
        checkSolidColor(operation, image.value, 3, 2, background);
    }
    // Fast resize leaves contents undefined. Define every physical pixel before
    // checking that logical writes use the new origin and the entire new canvas.
    std::fill_n(pixels, 6, EGEARGB(61, 7, 13, 19));
    const ege::color_t expected[2][3] = {{EGERGB(31, 61, 91), EGERGB(41, 71, 101), EGERGB(51, 81, 111)},
        {EGERGB(101, 41, 81), EGERGB(111, 51, 91), EGERGB(121, 61, 101)}};
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 3; ++x) {
            ege::putpixel(x, y, expected[y][x], image.value);
        }
    }
    ege_test::checkPixels(operation, image.value, expected);
    EGE_CHECK_EQ(ege::getpixel(0, 0, image.value), expected[0][0]);
    EGE_CHECK_EQ(ege::getpixel(2, 1, image.value), expected[1][2]);
}

void testSameSizeResize(bool fast, int clip)
{
    const char*        operation  = fast ? "same-size resize_f" : "same-size resize";
    const ege::color_t background = EGERGB(17, 29, 53);
    ege::color_t       original[4][5], expected[4][5];
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 5; ++x) {
            original[y][x] = EGEARGB(41 + 7 * x + y, 11 + 31 * x, 23 + 37 * y, 17 + 3 * x + 5 * y);
            expected[y][x] = fast ? original[y][x] : background;
        }
    }
    ege_test::Image image(5, 4);
    if (!ege_test::writePixels(image.value, original)) {
        return;
    }
    auto* before = ege::getbuffer(image.value);
    ege::setbkcolor_f(background, image.value);
    ege::setviewport(1, 1, 4, 3, clip, image.value);
    EGE_CHECK_EQ(fast ? ege::resize_f(image.value, 5, 4) : ege::resize(image.value, 5, 4), ege::grOk);
    auto* pixels = checkedBuffer(operation, image.value, 5, 4);
    if (!pixels) {
        return;
    }
    // Preserve the existing no-allocation path when dimensions do not change.
    // Standard resize still clears every physical pixel, including outside the viewport.
    EGE_CHECK_EQ(pixels, before);
    ege_test::checkViewport(operation, image.value, 1, 1, 4, 3, clip);
    EGE_CHECK_EQ(ege::getbkcolor(image.value), background);
    ege_test::checkPixels(operation, image.value, expected);
    pixels[19] = expected[3][4] = 0x71426385U;
    ege::putpixel(1, 0, EGERGB(83, 107, 137), image.value);
    expected[1][2] = EGERGB(83, 107, 137);
    ege_test::checkPixels("same-size result remains writable", image.value, expected);
    EGE_CHECK_EQ(ege::getpixel(1, 0, image.value), expected[1][2]);
}

void testFailedResize(bool fast)
{
#if defined(__APPLE__) || defined(__linux__) || \
    (defined(_WIN32) && defined(EGE_TEST_WINDOWS_SAFE_RESIZE_FAILURE) && EGE_TEST_WINDOWS_SAFE_RESIZE_FAILURE)
    // Current source backends reject these dimensions before allocation.
    // Windows requires the source target's explicit checked-allocation marker.
    const char*     operation = fast ? "failed resize_f" : "failed resize";
    ege_test::Image image(2, 2);
    ege::color_t*   pixels = checkedBuffer(operation, image.value, 2, 2);
    if (!pixels) {
        return;
    }
    const ege::color_t original[2][2] = {{0xff102030U, 0x80402010U}, {0x40100804U, 0x20080402U}};
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 2; ++x) {
            pixels[y * 2 + x] = original[y][x];
        }
    }
    const ege::color_t background = EGERGB(7, 11, 13);
    ege::setbkcolor_f(background, image.value);
    ege::setviewport(1, 0, 2, 2, 1, image.value);
    ege_test::checkViewport("before failed resize", image.value, 1, 0, 2, 2, 1);
    const int maximum = std::numeric_limits<int>::max();
    const int result = fast ? ege::resize_f(image.value, maximum, maximum) : ege::resize(image.value, maximum, maximum);
    if (!EGE_CHECK(result != ege::grOk)) {
        std::cerr << operation << " size=INT_MAX x INT_MAX expected=nonzero actual=" << result << '\n';
        return;
    }
#ifdef _WIN32
    EGE_CHECK_EQ(result, ege::grAllocError);
#endif
    ege::color_t* after = checkedBuffer(operation, image.value, 2, 2);
    if (!after) {
        return;
    }
    if (!EGE_CHECK_EQ(after, pixels)) {
        return;
    }
    EGE_CHECK_EQ(ege::getbkcolor(image.value), background);
    ege_test::checkViewport(operation, image.value, 1, 0, 2, 2, 1);
    ege_test::checkPixels(operation, image.value, original);

    const ege::color_t marker                   = EGERGB(83, 107, 137);
    const ege::color_t expectedAfterWrite[2][2] = {{original[0][0], original[0][1]}, {original[1][0], marker}};
    ege::putpixel(0, 1, marker, image.value);
    ege::putpixel(-1, 1, EGERGB(181, 53, 79), image.value);
    ege_test::checkPixels("old viewport remains writable after failure", image.value, expectedAfterWrite);
    EGE_CHECK_EQ(pixels[3], marker);
    EGE_CHECK_EQ(ege::getpixel(0, 1, image.value), marker);

    // Recovery starts from a default viewport so this allocation test is
    // independent of the custom-viewport reset on successful size changes.
    ege::setviewport(0, 0, 2, 2, 0, image.value);
    const int recovered = fast ? ege::resize_f(image.value, 3, 2) : ege::resize(image.value, 3, 2);
    if (!EGE_CHECK_EQ(recovered, ege::grOk)) {
        return;
    }
    pixels = checkedBuffer("resize after failure", image.value, 3, 2);
    if (!pixels) {
        return;
    }
    EGE_CHECK_EQ(ege::getbkcolor(image.value), background);
    ege_test::checkViewport(operation, image.value, 0, 0, 3, 2, 0);
    const ege::color_t restored[2][3] = {
        {0xff112233U, 0xff223344U, 0xff334455U}, {0xff445566U, 0xff556677U, 0xff667788U}};
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 3; ++x) {
            pixels[y * 3 + x] = restored[y][x];
        }
    }
    ege_test::checkPixels("write after resize failure", image.value, restored);
    EGE_CHECK_EQ(ege::getpixel(2, 1, image.value), restored[1][2]);
#else
    // Unmarked Windows SDKs and other backends have no verified safe failure input.
    (void)fast;
#endif
}

#ifdef _WIN32
// BitBlt only guarantees the visible RGB channels.
const ege::color_t copyMask = 0x00ffffffU;
#else
const ege::color_t copyMask = 0xffffffffU;
#endif

void testSubimageOwnership(bool releaseSourceFirst)
{
    ege_test::Image source(5, 4);
    ege_test::Image copy(1, 1);
    ege::color_t*   sourcePixels = checkedBuffer("subimage source", source.value, 5, 4);
    if (!sourcePixels || !checkedBuffer("subimage destination", copy.value, 1, 1)) {
        return;
    }
    ege::color_t expectedSource[4][5] = {{0xff101001U, 0xff201002U, 0xff301003U, 0xff401004U, 0xff501005U},
        {0xff102011U, 0xff202012U, 0xff302013U, 0xff402014U, 0xff502015U},
        {0xff103021U, 0xff203022U, 0xff303023U, 0xff403024U, 0xff503025U},
        {0xff104031U, 0xff204032U, 0xff304033U, 0xff404034U, 0xff504035U}};
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 5; ++x) {
            sourcePixels[y * 5 + x] = expectedSource[y][x];
        }
    }
    if (!EGE_CHECK_EQ(ege::getimage(copy.value, source.value, 1, 1, 3, 2), ege::grOk)) {
        return;
    }
    ege::color_t* copyPixels = checkedBuffer("subimage(1,1,3,2)", copy.value, 3, 2);
    if (!copyPixels) {
        return;
    }
    ege::color_t expectedCopy[2][3] = {
        {0xff202012U, 0xff302013U, 0xff402014U}, {0xff203022U, 0xff303023U, 0xff403024U}};
    ege_test::checkPixels("subimage six pixels", copy.value, expectedCopy, copyMask);
    ege_test::checkPixels("source after copy", source.value, expectedSource);

    copyPixels[0] = expectedCopy[0][0] = 0xff987654U;
    ege_test::checkPixels("source after modifying copy", source.value, expectedSource);
    sourcePixels[2 * 5 + 2] = expectedSource[2][2] = 0xff123456U;
    ege_test::checkPixels("copy after modifying source", copy.value, expectedCopy, copyMask);
    ege_test::checkPixels("modified source", source.value, expectedSource);

    if (releaseSourceFirst) {
        ege::delimage(source.value);
        source.value = nullptr;
        ege_test::checkPixels("copy after deleting source", copy.value, expectedCopy, copyMask);
        copyPixels[5] = expectedCopy[1][2] = 0xff765432U;
        ege_test::checkPixels("write copy after deleting source", copy.value, expectedCopy, copyMask);
        EGE_CHECK_EQ(ege::getpixel(2, 1, copy.value), expectedCopy[1][2]);
    } else {
        ege::delimage(copy.value);
        copy.value = nullptr;
        ege_test::checkPixels("source after deleting copy", source.value, expectedSource);
        sourcePixels[19] = expectedSource[3][4] = 0xff765432U;
        ege_test::checkPixels("write source after deleting copy", source.value, expectedSource);
        EGE_CHECK_EQ(ege::getpixel(4, 3, source.value), expectedSource[3][4]);
    }
}

} // namespace

int main()
{
    testCreation();
    testResize(false);
    testResize(true);
    testResizeResetsCustomViewport(false);
    testResizeResetsCustomViewport(true);
    for (bool fast : {false, true}) {
        for (int clip : {1, 0}) {
            testCustomViewportShrink(fast, clip);
            testSameSizeResize(fast, clip);
        }
    }
    testFailedResize(false);
    testFailedResize(true);
    testSubimageOwnership(true);
    testSubimageOwnership(false);
    return ege_test::finish("api.image");
}
