#include "test_support.h"

namespace {

const ege::color_t alphaPixels[1][3] = {
    {0x00000000U, 0x80800000U, 0xff0000ffU}
};
const ege::color_t bmpPixels[2][3] = {
    {0xffff0000U, 0xff00ff00U, 0xff0000ffU},
    {0xffffff00U, 0xffff00ffU, 0xff00ffffU}
};
const ege::color_t gifPixels[2][3] = {
    {0xff0000ffU, 0xffff0000U, 0xff00ff00U},
    {0xff00ff00U, 0xffff0000U, 0xff0000ffU}
};

const ege::color_t* checkedBuffer(const char* input, ege::PCIMAGE image, int width, int height)
{
    if (!EGE_CHECK(image != nullptr) || !EGE_CHECK_EQ(ege::getwidth(image), width) ||
        !EGE_CHECK_EQ(ege::getheight(image), height)) {
        std::cerr << input << " expected size=" << width << 'x' << height << '\n';
        return nullptr;
    }
    const ege::color_t* pixels = ege::getbuffer(image);
    if (!EGE_CHECK(pixels != nullptr)) {
        std::cerr << input << " has no pixel buffer\n";
        return nullptr;
    }
    return pixels;
}

bool load(ege::PIMAGE image, const char* path, int width = 0, int height = 0)
{
    if (!EGE_CHECK(image != nullptr)) {
        return false;
    }
    const int result = ege::getimage(image, path, width, height);
    if (!EGE_CHECK_EQ(result, ege::grOk)) {
        std::cerr << "getimage input=" << path << " requested size=" << width << 'x' << height << '\n';
        return false;
    }
    return true;
}

void checkGray(const char* input, ege::PCIMAGE image, int width, int height)
{
    const ege::color_t* pixels = checkedBuffer(input, image, width, height);
    if (!pixels) {
        return;
    }
    const ege::color_t center = pixels[(height / 2) * width + width / 2];
    const ege::color_t channels[] = {EGEGET_R(center), EGEGET_G(center), EGEGET_B(center)};
    for (int channel = 0; channel < 3; ++channel) {
        if (!EGE_CHECK(channels[channel] >= 127 && channels[channel] <= 129)) {
            std::cerr << input << " center=(" << width / 2 << ',' << height / 2
                      << ") channel=" << "RGB"[channel] << " expected=128 +/- 1 actual="
                      << channels[channel] << '\n';
        }
    }
}

void testIndependentDecoding()
{
    ege_test::Image image(1, 1);
    if (load(image.value, "fixtures/alpha.png")) {
        ege_test::checkPixels("fixtures/alpha.png premultiplied ARGB", image.value, alphaPixels);
    }
    if (load(image.value, "fixtures/odd.bmp")) {
        ege_test::checkPixels("fixtures/odd.bmp", image.value, bmpPixels, 0x00ffffffU);
    }
    if (load(image.value, "fixtures/palette.gif")) {
        ege_test::checkPixels("fixtures/palette.gif palette RGB", image.value, gifPixels, 0x00ffffffU);
    }
    if (load(image.value, "fixtures/gray.jpg")) {
        checkGray("fixtures/gray.jpg", image.value, 8, 8);
    }
}

void testScaledLoad()
{
    ege_test::Image image(1, 1);
    const int dimensions[][4] = {{48, 32, 48, 32}, {0, 32, 8, 32}, {48, 0, 48, 8}};
    for (const auto& size : dimensions) {
        if (load(image.value, "fixtures/gray.jpg", size[0], size[1])) {
            checkGray("scaled fixtures/gray.jpg", image.value, size[2], size[3]);
        }
    }
    if (!load(image.value, "fixtures/odd.bmp", 48, 32)) {
        return;
    }
    const ege::color_t* pixels = checkedBuffer("scaled fixtures/odd.bmp", image.value, 48, 32);
    if (!pixels) {
        return;
    }
    const struct { int x, y; ege::color_t color; } samples[] = {
        {4, 4, 0xffff0000U}, {43, 4, 0xff0000ffU},
        {4, 27, 0xffffff00U}, {43, 27, 0xff00ffffU}
    };
    for (const auto& sample : samples) {
        const ege::color_t actual = pixels[sample.y * 48 + sample.x];
        const ege::color_t channels[] = {EGEGET_R(actual), EGEGET_G(actual), EGEGET_B(actual)};
        const ege::color_t expected[] = {EGEGET_R(sample.color), EGEGET_G(sample.color), EGEGET_B(sample.color)};
        for (int channel = 0; channel < 3; ++channel) {
            const bool bright = expected[channel] == 255;
            if (!EGE_CHECK(bright ? channels[channel] >= 192 : channels[channel] <= 64)) {
                std::cerr << "scaled fixtures/odd.bmp at (" << sample.x << ',' << sample.y
                          << ") channel=" << "RGB"[channel] << " expected="
                          << (bright ? ">=192" : "<=64") << " actual=" << channels[channel] << '\n';
            }
        }
    }
}

} // namespace

int main()
{
    testIndependentDecoding();
    testScaledLoad();
    return ege_test::finish("api.codec");
}
