#include "test_support.h"
#include "copy_sample.h"

#include <algorithm>

namespace
{
using namespace ege;
using ege_test::checkPixels;
using ege_test::copyPixels;
using ege_test::Image;
using ege_test::writePixels;

constexpr color_t rgbMask    = 0x00ffffffU;
constexpr color_t background = EGEARGB(83, 129, 65, 29);

void testCaptureAndTarget()
{
    Image canvas(4, 3), captured(1, 1);
    if (!writePixels(canvas.value, copyPixels) || !EGE_CHECK(captured.value != nullptr)) {
        return;
    }

    PIMAGE previous = gettarget();
    EGE_CHECK_EQ(settarget(canvas.value), grOk);
    EGE_CHECK(gettarget() == canvas.value);
    HDC dc = getHDC();
    if (EGE_CHECK(dc != nullptr)) {
        EGE_CHECK(dc == getHDC(canvas.value));
        EGE_CHECK(dc != getHDC(captured.value));
        EGE_CHECK_EQ(GetPixel(dc, 2, 1), RGB(131, 149, 157));
        EGE_CHECK(SetPixelV(dc, 1, 1, RGB(9, 45, 123)));
    }

    setviewport(1, 1, 4, 3, 1);
    EGE_CHECK_EQ(getimage(captured.value, 0, 0, 2, 2), grOk);
    GdiFlush();
    const color_t crop[2][2] = {{EGERGB(9, 45, 123), copyPixels[1][2]}, {copyPixels[2][1], copyPixels[2][2]}};
    // GDI does not guarantee the high byte of a SetPixelV result.
    checkPixels("capture current target from viewport origin", captured.value, crop, rgbMask);
    EGE_CHECK(gettarget() == canvas.value);

    EGE_CHECK_EQ(settarget(captured.value), grOk);
    EGE_CHECK(getHDC() == getHDC(captured.value));
    putimage(0, 0, 1, 2, canvas.value, 2, 0);
    GdiFlush();
    const color_t column[2][2] = {{copyPixels[1][3], copyPixels[1][2]}, {copyPixels[2][3], copyPixels[2][2]}};
    checkPixels("copy from former target using its viewport", captured.value, column);
    ege_test::checkViewport("former target", canvas.value, 1, 1, 4, 3, 1);
    EGE_CHECK_EQ(settarget(previous), grOk);
    EGE_CHECK(gettarget() == previous);
}

void testClippedTransfers()
{
    Image   source(4, 3), target(6, 5);
    color_t expected[5][6];
    for (auto& row : expected) {
        std::fill_n(row, 6, background);
    }
    if (!writePixels(source.value, copyPixels) || !writePixels(target.value, expected)) {
        return;
    }
    PIMAGE previous = gettarget();
    settarget(target.value);
    // Clipping the source on the left moves the first copied pixel right by one.
    putimage(0, 1, 4, 2, source.value, -1, 1);
    GdiFlush();
    for (int y = 1; y <= 2; ++y) {
        std::copy_n(copyPixels[y], 3, &expected[y][1]);
    }
    checkPixels("negative source x", target.value, expected);

    setviewport(2, 1, 5, 4, 1);
    putimage(-1, 0, 4, 4, source.value, 1, 0, 2, 2, SRCCOPY);
    GdiFlush();
    for (int y = 1; y < 4; ++y) {
        for (int x = 2; x < 5; ++x) {
            expected[y][x] = copyPixels[(y - 1) / 2][1 + (x - 1) / 2];
        }
    }
    checkPixels("stretch clipped by destination viewport", target.value, expected);
    checkPixels("source unchanged by clipped transfers", source.value, copyPixels);
    settarget(previous);
}

void testSelfCopy()
{
    Image canvas(4, 3);
    if (!writePixels(canvas.value, copyPixels)) {
        return;
    }
    PIMAGE previous = gettarget();
    settarget(canvas.value);
    putimage(1, 1, 3, 2, canvas.value, 0, 0);
    GdiFlush();
    color_t expected[3][4];
    std::memcpy(expected, copyPixels, sizeof expected);
    for (int y = 0; y < 2; ++y) {
        std::copy_n(copyPixels[y], 3, &expected[y + 1][1]);
    }
    checkPixels("overlapping self-copy uses original pixels", canvas.value, expected);
    settarget(previous);
}

// Bits 16..23 of a Win32 ROP3 are the truth table indexed by pattern, source and destination.
color_t rasterResult(DWORD rop, color_t pattern, color_t source, color_t destination)
{
    color_t result = 0;
    for (unsigned bit = 0; bit < 24; ++bit) {
        const unsigned index =
            (((pattern >> bit) & 1) << 2) | (((source >> bit) & 1) << 1) | ((destination >> bit) & 1);
        result |= ((rop >> (16 + index)) & 1U) << bit;
    }
    return result;
}

void testRasterOperations()
{
    Image source(4, 3), target(4, 3);
    if (!writePixels(source.value, copyPixels) || !EGE_CHECK(target.value != nullptr)) {
        return;
    }

    const struct
    {
        const char* name;
        DWORD       code;
    } cases[] = {{"SRCCOPY", SRCCOPY}, {"SRCPAINT", SRCPAINT}, {"SRCAND", SRCAND}, {"SRCINVERT", SRCINVERT},
        {"SRCERASE", SRCERASE}, {"NOTSRCCOPY", NOTSRCCOPY}, {"NOTSRCERASE", NOTSRCERASE}, {"MERGECOPY", MERGECOPY},
        {"MERGEPAINT", MERGEPAINT}, {"PATCOPY", PATCOPY}, {"PATPAINT", PATPAINT}, {"PATINVERT", PATINVERT},
        {"DSTINVERT", DSTINVERT}, {"BLACKNESS", BLACKNESS}, {"WHITENESS", WHITENESS}};

    PIMAGE previous = gettarget();
    settarget(target.value);
    constexpr color_t pattern = EGERGB(73, 188, 51);
    setfillcolor(pattern);
    for (const auto& sample : cases) {
        color_t expected[3][4];
        for (auto& row : expected) {
            std::fill_n(row, 4, background);
        }
        if (!writePixels(target.value, expected)) {
            break;
        }
        putimage(0, 0, source.value, sample.code);
        GdiFlush();
        for (int y = 0; y < 3; ++y) {
            for (int x = 0; x < 4; ++x) {
                expected[y][x] = rasterResult(sample.code, pattern, copyPixels[y][x], background);
            }
        }
        checkPixels(sample.name, target.value, expected, rgbMask);
        checkPixels("raster source", source.value, copyPixels);
    }
    settarget(previous);
}
} // namespace

int main()
{
    testCaptureAndTarget();
    testClippedTransfers();
    testSelfCopy();
    testRasterOperations();
    return ege_test::finish("api.target_copy");
}
