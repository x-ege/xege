#include <graphics.h>

#include <cstdio>

int main()
{
    const int width = 3;
    const int height = 2;
    ege::PIMAGE image = ege::newimage(width, height);
    if (image == nullptr) {
        std::fprintf(stderr, "sdk.consumer: newimage(3, 2) failed\n");
        return 1;
    }
    const int actualWidth = ege::getwidth(image);
    const int actualHeight = ege::getheight(image);
    if (actualWidth != width || actualHeight != height) {
        std::fprintf(stderr, "sdk.consumer: size expected=3x2 actual=%dx%d\n",
                     actualWidth, actualHeight);
        ege::delimage(image);
        return 1;
    }

    const ege::color_t background = EGERGB(4, 8, 12);
    const ege::color_t first = EGERGB(17, 34, 51);
    const ege::color_t last = EGERGB(68, 85, 102);
    ege::setbkcolor(background, image);
    ege::cleardevice(image);
    ege::putpixel(0, 0, first, image);
    ege::putpixel(2, 1, last, image);
    const ege::color_t expected[height][width] = {
        {first, background, background},
        {background, background, last}
    };
    const ege::color_t* pixels = ege::getbuffer(image);
    if (pixels == nullptr) {
        std::fprintf(stderr, "sdk.consumer: getbuffer failed\n");
        ege::delimage(image);
        return 1;
    }

    int failures = 0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const ege::color_t actual = ege::getpixel(x, y, image);
            const ege::color_t buffered = pixels[y * width + x];
            if (actual != expected[y][x] || buffered != expected[y][x]) {
                std::fprintf(stderr,
                    "sdk.consumer: pixel=(%d,%d) expected=0x%08lx getpixel=0x%08lx buffer=0x%08lx\n",
                    x, y, static_cast<unsigned long>(expected[y][x]),
                    static_cast<unsigned long>(actual), static_cast<unsigned long>(buffered));
                ++failures;
            }
        }
    }
    ege::delimage(image);
    if (failures != 0) {
        return 1;
    }

    std::printf("sdk.consumer passed: 3x2 pixels; __cplusplus=%ld\n",
                static_cast<long>(__cplusplus));
#if defined(_MSVC_LANG)
    std::printf("_MSVC_LANG=%ld\n", static_cast<long>(_MSVC_LANG));
#endif
    return 0;
}
