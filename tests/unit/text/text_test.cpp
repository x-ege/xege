#include "test_support.h"
#include "text_samples.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace
{

namespace samples = ege::test::text_samples;

const int          kWidth        = 640;
const int          kHeight       = 320;
const int          kAnchorX      = kWidth / 2;
const int          kAnchorY      = kHeight / 2;
const ege::color_t kBackground   = EGERGB(7, 11, 19);
const ege::color_t kRgb          = 0x00ffffffU;
const int          kHorizontal[] = {ege::LEFT_TEXT, ege::CENTER_TEXT, ege::RIGHT_TEXT};
const int          kVertical[]   = {ege::TOP_TEXT, ege::CENTER_TEXT, ege::BOTTOM_TEXT};

struct Bounds
{
    int left   = kWidth;
    int top    = kHeight;
    int right  = -1;
    int bottom = -1;
    int count  = 0;
};

bool prepare(ege::PIMAGE image)
{
    if (!ege_test::checkedBuffer("text canvas", image, kWidth, kHeight)) {
        return false;
    }
    ege::setbkcolor(kBackground, image);
    ege::setbkmode(TRANSPARENT, image);
    ege::settextcolor(WHITE, image);
    ege::setfont(samples::kFontHeight, 0, samples::kFontFace, image);
    ege::ege_enable_aa(false, image);
    return true;
}

void clear(ege::PIMAGE image)
{
    ege::setviewport(0, 0, kWidth, kHeight, 1, image);
    ege::cleardevice(image);
}

Bounds bounds(const std::string& input, ege::PCIMAGE image)
{
    Bounds              result;
    const ege::color_t* pixels = ege_test::checkedBuffer(input.c_str(), image, kWidth, kHeight);
    if (!pixels) {
        return result;
    }
    for (int y = 0; y < kHeight; ++y) {
        for (int x = 0; x < kWidth; ++x) {
            if ((pixels[y * kWidth + x] & kRgb) == (kBackground & kRgb)) {
                continue;
            }
            result.left   = std::min(result.left, x);
            result.top    = std::min(result.top, y);
            result.right  = std::max(result.right, x);
            result.bottom = std::max(result.bottom, y);
            ++result.count;
        }
    }
    std::cout << input << " pixels=" << result.count << " bounds=(" << result.left << ',' << result.top << ','
              << result.right << ',' << result.bottom << ")\n";
    return result;
}

void checkVisible(const std::string& input, const Bounds& actual)
{
    ege_test::check(actual.count > 0, (input + " has visible text").c_str(), __FILE__, __LINE__);
    if (actual.count > 0) {
        ege_test::check(actual.left > 0 && actual.top > 0 && actual.right < kWidth - 1 && actual.bottom < kHeight - 1,
            (input + " fits inside canvas").c_str(), __FILE__, __LINE__);
    }
}

void checkNear(const std::string& input, int actual, double expected)
{
    // Two pixels cover integer metric rounding and rasterized glyph-edge rounding.
    if (std::abs(actual - expected) > 2.0) {
        std::cerr << input << " expected=" << expected << " +/-2px actual=" << actual << '\n';
        ++ege_test::failures();
    }
}

Bounds draw(const std::string& input, ege::PIMAGE image, const wchar_t* text, int horizontal, int vertical)
{
    clear(image);
    ege::settextjustify(horizontal, vertical, image);
    ege::outtextxy(kAnchorX, kAnchorY, text, image);
    return bounds(input, image);
}

void checkCrop(const std::string& input, ege::PCIMAGE image, ege::PCIMAGE reference, int left, int top, int right,
    int bottom, bool saveSample = false)
{
    const ege::color_t* actual   = ege_test::checkedBuffer(input.c_str(), image, kWidth, kHeight);
    const ege::color_t* original = reference ? ege_test::checkedBuffer(input.c_str(), reference, kWidth, kHeight) :
                                               nullptr;
    if (!actual || (reference && !original)) {
        return;
    }
    const auto insideCrop = [&](int x, int y) { return x >= left && x < right && y >= top && y < bottom; };
    int        viewLeft, viewTop, viewRight, viewBottom, clip;
    ege::getviewport(&viewLeft, &viewTop, &viewRight, &viewBottom, &clip, image);
    int insideDifferences = 0, outsideDifferences = 0;
    for (int y = 0; y < kHeight; ++y) {
        for (int x = 0; x < kWidth; ++x) {
            const bool         inside   = insideCrop(x, y);
            const int          index    = y * kWidth + x;
            const ege::color_t expected = inside && original ? original[index] : kBackground;
            // Glyph coverage is RGB; the untouched area must preserve all 32 bits.
            const ege::color_t mask = inside ? kRgb : 0xffffffffU;
            if ((actual[index] & mask) == (expected & mask)) {
                continue;
            }
            int& differences = inside ? insideDifferences : outsideDifferences;
            if (++differences == 1) {
                std::cerr << input << (inside ? " inside RGB" : " outside ARGB32") << " physical=(" << x << ',' << y
                          << ") logical=(" << x - viewLeft << ',' << y - viewTop << ") viewport=(" << viewLeft << ','
                          << viewTop << ',' << viewRight << ',' << viewBottom << ") clip=" << clip << " expected=0x"
                          << std::hex << (expected & mask) << " actual=0x" << (actual[index] & mask) << std::dec
                          << '\n';
            }
        }
    }
    ege_test::checkEqual(insideDifferences, 0, (input + " inside differences").c_str(), __FILE__, __LINE__);
    ege_test::checkEqual(outsideDifferences, 0, (input + " outside differences").c_str(), __FILE__, __LINE__);
    if (saveSample) {
        ege_test::saveComparison("text", image, kWidth, kHeight,
            [&](int x, int y) { return insideCrop(x, y) && original ? original[y * kWidth + x] : kBackground; });
    }
}

void testEmpty(const samples::Sample& sample, ege::PIMAGE image)
{
    EGE_CHECK_EQ(ege::textwidth(sample.text, image), 0);
    EGE_CHECK(ege::textheight(sample.text, image) >= 0);
    for (int horizontal : kHorizontal) {
        for (int vertical : kVertical) {
            const std::string input =
                std::string(sample.name) + " h=" + std::to_string(horizontal) + " v=" + std::to_string(vertical);
            draw(input, image, sample.text, horizontal, vertical);
            checkCrop(input, image, nullptr, 0, 0, 0, 0);
        }
    }
    clear(image);
    ege::outtextxy(kAnchorX, kAnchorY, "", image);
    checkCrop("empty narrow", image, nullptr, 0, 0, 0, 0);
    EGE_CHECK_EQ(ege::textwidth("", image), 0);
    EGE_CHECK(ege::textheight("", image) >= 0);
}

void testSample(const samples::Sample& sample)
{
    ege_test::Image reference(kWidth, kHeight), image(kWidth, kHeight);
    if (!prepare(reference.value) || !prepare(image.value)) {
        return;
    }
    const int width  = ege::textwidth(sample.text, image.value);
    const int height = ege::textheight(sample.text, image.value);
    std::cout << sample.name << " metrics=" << width << 'x' << height << '\n';
    if (!*sample.text) {
        testEmpty(sample, image.value);
        return;
    }
    const std::string input = sample.name;
    ege_test::check(width > 0, (input + " positive width").c_str(), __FILE__, __LINE__);
    ege_test::check(height > 0, (input + " positive height").c_str(), __FILE__, __LINE__);
    const Bounds baseline = draw(input + " left/top", reference.value, sample.text, ege::LEFT_TEXT, ege::TOP_TEXT);
    checkVisible(input + " left/top", baseline);

    Bounds horizontal[3], vertical[3];
    horizontal[0] = vertical[0] = baseline;
    for (int i = 1; i < 3; ++i) {
        const std::string name = input + " horizontal=" + std::to_string(i);
        horizontal[i]          = draw(name, image.value, sample.text, kHorizontal[i], ege::TOP_TEXT);
        checkVisible(name, horizontal[i]);
        if (baseline.count > 0 && horizontal[i].count > 0) {
            checkNear(name + " left shift", baseline.left - horizontal[i].left, width * i / 2.0);
            checkNear(name + " right shift", baseline.right - horizontal[i].right, width * i / 2.0);
            checkNear(name + " top", horizontal[i].top, baseline.top);
            checkNear(name + " bottom", horizontal[i].bottom, baseline.bottom);
        }
        const std::string verticalName = input + " vertical=" + std::to_string(i);
        vertical[i]                    = draw(verticalName, image.value, sample.text, ege::LEFT_TEXT, kVertical[i]);
        checkVisible(verticalName, vertical[i]);
        if (baseline.count > 0 && vertical[i].count > 0) {
            checkNear(verticalName + " top shift", baseline.top - vertical[i].top, height * i / 2.0);
            checkNear(verticalName + " bottom shift", baseline.bottom - vertical[i].bottom, height * i / 2.0);
            checkNear(verticalName + " left", vertical[i].left, baseline.left);
            checkNear(verticalName + " right", vertical[i].right, baseline.right);
        }
    }
    ege_test::check(horizontal[0].left > horizontal[1].left && horizontal[1].left > horizontal[2].left,
        (input + " left/center/right order").c_str(), __FILE__, __LINE__);
    ege_test::check(vertical[0].top > vertical[1].top && vertical[1].top > vertical[2].top,
        (input + " top/middle/bottom order").c_str(), __FILE__, __LINE__);

    if (baseline.count > 0) {
        const int left = baseline.left - 2, top = baseline.top - 2;
        const int right = (baseline.left + baseline.right + 1) / 2, bottom = baseline.bottom + 3;
        clear(image.value);
        ege::setviewport(left, top, right, bottom, 1, image.value);
        ege_test::checkViewport(input.c_str(), image.value, left, top, right, bottom, 1);
        ege::settextjustify(ege::LEFT_TEXT, ege::TOP_TEXT, image.value);
        ege::outtextxy(kAnchorX - left, kAnchorY - top, sample.text, image.value);
        const Bounds clipped = bounds(input + " left half clipped", image.value);
        checkVisible(input + " left half clipped", clipped);
        ege_test::check(
            clipped.count < baseline.count, (input + " clip removes visible pixels").c_str(), __FILE__, __LINE__);
        // Keep the artifact markers ahead of CTest's passed-output truncation.
        checkCrop(input + " half clip", image.value, reference.value, left, top, right, bottom,
            &sample == &samples::kSamples[0]);
    }

    if (&sample == &samples::kSamples[0]) {
        EGE_CHECK_EQ(ege::textwidth(samples::kAscii, reference.value), width);
        EGE_CHECK_EQ(ege::textheight(samples::kAscii, reference.value), height);
        clear(image.value);
        ege::settextjustify(ege::LEFT_TEXT, ege::TOP_TEXT, image.value);
        ege::outtextxy(kAnchorX, kAnchorY, samples::kAscii, image.value);
        checkVisible("ascii narrow", bounds("ascii narrow", image.value));
        checkCrop("ascii narrow/wide", image.value, reference.value, 0, 0, kWidth, kHeight);
    }
}

} // namespace

int main()
{
    std::cout << "api.text font=" << samples::kFontFace << " height=" << samples::kFontHeight
              << " width=0 canvas=" << kWidth << 'x' << kHeight << " anchor=(" << kAnchorX << ',' << kAnchorY
              << ") aa=off bitmap-scale=1\n";
    for (const samples::Sample& sample : samples::kSamples) {
        testSample(sample);
    }
    return ege_test::finish("api.text");
}
