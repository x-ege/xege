#include "test_support.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace
{

const int alphas[] = {0, 1, 127, 128, 254, 255};

int roundedRatio(int numerator, int denominator)
{
    return (numerator + denominator / 2) / denominator;
}

void checkColor(const char* operation, ege::color_t src, ege::color_t dst, int factor, ege::color_t actual,
    ege::color_t expected, int rgbTolerance = 0)
{
    const unsigned int shifts[]   = {24, 16, 8, 0};
    const char*        channels[] = {"A", "R", "G", "B"};
    for (int i = 0; i < 4; ++i) {
        const int  actualChannel   = (actual >> shifts[i]) & 255;
        const int  expectedChannel = (expected >> shifts[i]) & 255;
        const int  tolerance       = i == 0 ? 0 : rgbTolerance;
        const bool passed          = tolerance == 0 ? EGE_CHECK_EQ(actualChannel, expectedChannel) :
                                                      EGE_CHECK(std::abs(actualChannel - expectedChannel) <= tolerance);
        if (!passed) {
            std::cerr << operation << " src=0x" << std::hex << src << " dst=0x" << dst << std::dec
                      << " factor=" << factor << " channel=" << channels[i] << " expected=" << expectedChannel
                      << " actual=" << actualChannel << " tolerance=" << tolerance << '\n';
        }
    }
}

bool checkNear(const char* sample, const char* component, float actual, float expected, float tolerance)
{
    if (EGE_CHECK(std::isfinite(actual) && std::abs(actual - expected) < tolerance)) {
        return true;
    }
    std::cerr << sample << ' ' << component << " expected=" << expected << " actual=" << actual
              << " tolerance=" << tolerance << '\n';
    return false;
}

bool checkHue(const char* sample, float actual, float expected)
{
    if (!EGE_CHECK(std::isfinite(actual) && actual >= 0.0f && actual <= 360.0f)) {
        std::cerr << sample << " hue=" << actual << " expected range=[0,360]\n";
        return false;
    }
    const float distance = std::abs(actual - expected);
    return checkNear(sample, "hue distance", std::min(distance, 360.0f - distance), 0.0f, 0.1f);
}

void testChannelsAndGray()
{
    const ege::color_t color = EGEARGB(128, 17, 34, 51);
    EGE_CHECK_EQ(color, 0x80112233U);
    EGE_CHECK_EQ(EGEGET_A(color), 128U);
    EGE_CHECK_EQ(EGEGET_R(color), 17U);
    EGE_CHECK_EQ(EGEGET_G(color), 34U);
    EGE_CHECK_EQ(EGEGET_B(color), 51U);
    EGE_CHECK_EQ(EGERGBA(17, 34, 51, 128), 0x80112233U);
    EGE_CHECK_EQ(EGERGB(17, 34, 51), 0xff112233U);
    EGE_CHECK_EQ(EGEACOLOR(127, color), 0x7f112233U);
    EGE_CHECK_EQ(EGECOLORA(color, 127), 0x7f112233U);
    EGE_CHECK_EQ(EGEGRAY(64), 0xff404040U);
    EGE_CHECK_EQ(EGEGRAYA(64, 127), 0x7f404040U);
    EGE_CHECK_EQ(EGEAGRAY(127, 64), 0x7f404040U);

    const struct
    {
        ege::color_t rgb;
        int          gray;
    } samples[] = {{EGERGB(255, 0, 0), 76}, {EGERGB(0, 255, 0), 150}, {EGERGB(0, 0, 255), 29}, {EGERGB(0, 0, 0), 0},
        {EGERGB(255, 255, 255), 255}, {EGERGB(128, 128, 128), 128}};

    for (const auto& sample : samples) {
        checkColor("rgb2gray", sample.rgb, 0, 255, ege::rgb2gray(sample.rgb), EGEGRAY(sample.gray));
    }
}

void testHslAndHsv()
{
    const struct
    {
        const char*  name;
        ege::color_t rgb;
        float        hue, saturation, lightness, value;
    } samples[] = {{"red", EGERGB(255, 0, 0), 0.0f, 1.0f, 0.5f, 1.0f},
        {"green", EGERGB(0, 255, 0), 120.0f, 1.0f, 0.5f, 1.0f}, {"blue", EGERGB(0, 0, 255), 240.0f, 1.0f, 0.5f, 1.0f},
        {"black", EGERGB(0, 0, 0), 0.0f, 0.0f, 0.0f, 0.0f}, {"white", EGERGB(255, 255, 255), 0.0f, 0.0f, 1.0f, 1.0f},
        {"gray64", EGERGB(64, 64, 64), 0.0f, 0.0f, 64.0f / 255.0f, 64.0f / 255.0f},
        {"gray128", EGEGRAY(128), 0.0f, 0.0f, 128.0f / 255.0f, 128.0f / 255.0f},
        {"gray192", EGERGB(192, 192, 192), 0.0f, 0.0f, 192.0f / 255.0f, 192.0f / 255.0f}};

    for (const auto& sample : samples) {
        float h = std::numeric_limits<float>::quiet_NaN();
        float s = h, l = h;
        ege::rgb2hsl(sample.rgb, &h, &s, &l);
        const bool gray   = sample.saturation == 0.0f;
        const bool validH = gray ? EGE_CHECK(std::isfinite(h)) : checkHue(sample.name, h, sample.hue);
        const bool validS = checkNear(sample.name, "HSL S", s, sample.saturation, 0.001f);
        const bool validL = checkNear(sample.name, "HSL L", l, sample.lightness, 0.001f);
        if (validS && validL && validH) {
            checkColor("HSL round trip", sample.rgb, 0, 255, ege::hsl2rgb(gray ? 0.0f : h, s, l), sample.rgb);
        }
        checkColor(
            "known HSL", sample.rgb, 0, 255, ege::hsl2rgb(sample.hue, sample.saturation, sample.lightness), sample.rgb);

        h = s = l = std::numeric_limits<float>::quiet_NaN();
        ege::rgb2hsv(sample.rgb, &h, &s, &l);
        const bool validHsvH = gray ? EGE_CHECK(std::isfinite(h)) : checkHue(sample.name, h, sample.hue);
        const bool validHsvS = checkNear(sample.name, "HSV S", s, sample.saturation, 0.001f);
        const bool validV    = checkNear(sample.name, "HSV V", l, sample.value, 0.001f);
        if (validHsvS && validV && validHsvH) {
            checkColor("HSV round trip", sample.rgb, 0, 255, ege::hsv2rgb(gray ? 0.0f : h, s, l), sample.rgb);
        }
        checkColor(
            "known HSV", sample.rgb, 0, 255, ege::hsv2rgb(sample.hue, sample.saturation, sample.value), sample.rgb);
    }
    EGE_CHECK_EQ(ege::hsl2rgb(360.0f, 1.0f, 0.5f), 0xffff0000U);
    EGE_CHECK_EQ(ege::hsv2rgb(360.0f, 1.0f, 1.0f), 0xffff0000U);
}

void testEveryGrayHsl()
{
    for (int gray = 0; gray <= 255; ++gray) {
        const ege::color_t rgb               = EGEGRAY(gray);
        const float        expectedLightness = static_cast<float>(gray) / 255.0f;
        float              h                 = std::numeric_limits<float>::quiet_NaN();
        float              s = h, l = h;
        ege::rgb2hsl(rgb, &h, &s, &l);
        const bool validH = EGE_CHECK(std::isfinite(h));
        const bool validS = EGE_CHECK_EQ(s, 0.0f);
        const bool validL = checkNear("all gray", "HSL L", l, expectedLightness, 0.001f);
        if (!validH || !validS || !validL) {
            std::cerr << "exact gray=" << gray << " expected S=0 L=" << expectedLightness << " actual H=" << h
                      << " S=" << s << " L=" << l << '\n';
        }
        if (std::isfinite(h) && std::isfinite(s) && std::isfinite(l)) {
            checkColor("all gray HSL round trip", rgb, 0, 255, ege::hsl2rgb(0.0f, s, l), rgb);
        }
    }
}

ege::color_t scaledColor(ege::color_t color, int factor)
{
    return EGEARGB(roundedRatio(EGEGET_A(color) * factor, 255), roundedRatio(EGEGET_R(color) * factor, 255),
        roundedRatio(EGEGET_G(color) * factor, 255), roundedRatio(EGEGET_B(color) * factor, 255));
}

ege::color_t referencePremultiply(ege::color_t color)
{
    return EGEACOLOR(EGEGET_A(color), scaledColor(color, EGEGET_A(color)));
}

void testPremultiply()
{
    const ege::color_t colors[] = {EGERGB(200, 100, 50), EGERGB(1, 127, 128), EGERGB(0, 254, 255)};
    for (int alpha : alphas) {
        for (ege::color_t color : colors) {
            const ege::color_t input    = EGEACOLOR(alpha, color);
            const ege::color_t expected = referencePremultiply(input);
            const ege::color_t actual   = ege::color_premultiply(input);
            checkColor("premultiply", input, 0, alpha, actual, expected);
            EGE_CHECK(EGEGET_R(actual) <= EGEGET_A(actual));
            EGE_CHECK(EGEGET_G(actual) <= EGEGET_A(actual));
            EGE_CHECK(EGEGET_B(actual) <= EGEGET_A(actual));
            const ege::color_t restored = alpha == 0 ?
                0U :
                EGEARGB(alpha, roundedRatio(EGEGET_R(expected) * 255, alpha),
                    roundedRatio(EGEGET_G(expected) * 255, alpha), roundedRatio(EGEGET_B(expected) * 255, alpha));
            checkColor("unpremultiply quantized", expected, 0, alpha, ege::color_unpremultiply(expected), restored);
        }
    }
    EGE_CHECK_EQ(ege::color_premultiply(EGEARGB(128, 200, 100, 50)), 0x80643219U);
    EGE_CHECK_EQ(ege::color_unpremultiply(0U), 0U);
}

ege::color_t referenceColorBlend(ege::color_t dst, ege::color_t src, int alpha)
{
    return EGEARGB(EGEGET_A(dst), roundedRatio(EGEGET_R(src) * alpha + EGEGET_R(dst) * (255 - alpha), 255),
        roundedRatio(EGEGET_G(src) * alpha + EGEGET_G(dst) * (255 - alpha), 255),
        roundedRatio(EGEGET_B(src) * alpha + EGEGET_B(dst) * (255 - alpha), 255));
}

ege::color_t referenceAlphaBlend(ege::color_t dst, ege::color_t src, int factor)
{
    const int alpha = roundedRatio(EGEGET_A(src) * factor, 255);
    return EGEACOLOR(
        roundedRatio(255 * alpha + EGEGET_A(dst) * (255 - alpha), 255), referenceColorBlend(dst, src, alpha));
}

ege::color_t referencePremultipliedBlend(ege::color_t dst, ege::color_t src, int factor)
{
    src               = scaledColor(src, factor);
    const int inverse = 255 - EGEGET_A(src);
    return EGEARGB(EGEGET_A(src) + EGEGET_A(dst) * inverse / 255, EGEGET_R(src) + EGEGET_R(dst) * inverse / 255,
        EGEGET_G(src) + EGEGET_G(dst) * inverse / 255, EGEGET_B(src) + EGEGET_B(dst) * inverse / 255);
}

void testBlends()
{
    const ege::color_t destinations[] = {EGERGB(0, 0, 255), EGEARGB(73, 19, 101, 233), 0U};
    for (int alpha : alphas) {
        const ege::color_t src              = EGEARGB(alpha, 255, 127, 1);
        const ege::color_t premultipliedSrc = referencePremultiply(src);
        for (ege::color_t dst : destinations) {
            const ege::color_t premultipliedDst = referencePremultiply(dst);
            checkColor("alphablend", src, dst, 255, ege::alphablend(dst, src), referenceAlphaBlend(dst, src, 255));
            checkColor("premultiplied blend", premultipliedSrc, premultipliedDst, 255,
                ege::alphablend_premultiplied(premultipliedDst, premultipliedSrc),
                referencePremultipliedBlend(premultipliedDst, premultipliedSrc, 255));
            for (int factor : alphas) {
                const ege::color_t interpolated = referenceColorBlend(dst, src, factor);
                checkColor("colorblend", src, dst, factor, ege::colorblend(dst, src, factor), interpolated);
                checkColor("colorblend_f", src, dst, factor, ege::colorblend_f(dst, src, factor), interpolated,
                    factor == 0 || factor == 255 ? 0 : 1);
                checkColor("alphablend factor", src, dst, factor, ege::alphablend(dst, src, factor),
                    referenceAlphaBlend(dst, src, factor));
                checkColor("premultiplied blend factor", premultipliedSrc, premultipliedDst, factor,
                    ege::alphablend_premultiplied(premultipliedDst, premultipliedSrc, factor),
                    referencePremultipliedBlend(premultipliedDst, premultipliedSrc, factor));
            }
        }
    }
    EGE_CHECK_EQ(ege::alphablend(EGERGB(0, 0, 255), EGEARGB(128, 255, 0, 0)), 0xff80007fU);
}

} // namespace

int main()
{
    testChannelsAndGray();
    testHslAndHsv();
    testEveryGrayHsl();
    testPremultiply();
    testBlends();
    return ege_test::finish("unit.color");
}
