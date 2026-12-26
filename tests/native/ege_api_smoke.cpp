#include "test_support.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <iterator>
#include <limits>

namespace
{

int fail(const char* message)
{
    std::cerr << "EGE native API smoke failed: " << message << '\n';
    ege::closegraph();
    return 1;
}

void testViewportPixels()
{
    ege_test::Image image(8, 8);
    EGE_CHECK(image.value != nullptr);
    if (!image.value) {
        return;
    }
    const ege::color_t background = EGERGB(7, 11, 19);
    const int color = static_cast<int>(EGERGB(17, 34, 51));
    const int points[] = {
        0, 0, color, 3, 3, color + 1, -1, 0, color + 2,
        0, -1, color + 3, 4, 0, color + 4, 0, 4, color + 5,
        -3, 0, 1, 6, 0, 2, std::numeric_limits<int>::max(), 0, 3,
        std::numeric_limits<int>::min(), 0, 4
    };
    using PixelWriter = void (*)(int, int, ege::color_t, ege::PIMAGE);
    const struct { const char* name; PixelWriter write; } writers[] = {
        {"putpixel", ege::putpixel}, {"putpixel_withalpha", ege::putpixel_withalpha},
        {"putpixel_savealpha", ege::putpixel_savealpha}, {"putpixel_alphablend", ege::putpixel_alphablend},
        {"putpixel_alphablend factor", [](int x, int y, ege::color_t color, ege::PIMAGE target) {
            ege::putpixel_alphablend(x, y, color, 255, target);
        }}, {"putpixels", nullptr}
    };
    ege::setbkcolor(background, image.value);
    for (int clip : {1, 0}) {
        std::array<ege::color_t, 64> expected;
        expected.fill(background);
        expected[2 * 8 + 2] = color;
        expected[5 * 8 + 5] = color + 1;
        if (!clip) {
            expected[2 * 8 + 1] = color + 2;
            expected[1 * 8 + 2] = color + 3;
            expected[2 * 8 + 6] = color + 4;
            expected[6 * 8 + 2] = color + 5;
        }
        for (const auto& writer : writers) {
            ege::cleardevice(image.value);
            ege::setviewport(2, 2, 6, 6, clip, image.value);
            if (writer.write) {
                for (std::size_t index = 0; index < std::size(points); index += 3) {
                    writer.write(points[index], points[index + 1], points[index + 2], image.value);
                }
            } else {
                ege::putpixels(static_cast<int>(std::size(points) / 3), points, image.value);
            }
            const ege::color_t* pixels = ege::getbuffer(static_cast<ege::PCIMAGE>(image.value));
            const bool matches = pixels && std::equal(expected.begin(), expected.end(), pixels);
            if (!matches) {
                std::cerr << writer.name << " clip=" << clip << " viewport pixel mismatch\n";
            }
            EGE_CHECK(matches);
            EGE_CHECK(ege::getpixel(0, 0, image.value) == static_cast<ege::color_t>(color));
        }
    }
    ege::putpixel_f(0, 0, WHITE, image.value);
    const int physical[] = {7, 7, static_cast<int>(WHITE)};
    ege::putpixels_f(1, physical, image.value);
    EGE_CHECK(ege::getpixel_f(0, 0, image.value) == WHITE && ege::getpixel_f(7, 7, image.value) == WHITE);
}

} // namespace

int main()
{
    // Headless mode must be selected before initgraph. It creates the normal
    // global EGE drawing surface without constructing NSApplication/NSWindow.
    setenv("EGE_HEADLESS", "1", 1);

    constexpr int width  = 64;
    constexpr int height = 48;
    ege::initgraph(width, height, ege::INIT_NOBORDER | ege::INIT_RENDERMANUAL);
    if (ege::getHWnd() != nullptr) {
        return fail("headless initgraph unexpectedly created a native window");
    }
    if (ege::getwidth() != width || ege::getheight() != height) {
        return fail("headless canvas size did not reach the public API");
    }

    const ege::color_t background = EGERGB(4, 8, 12);
    const ege::color_t direct     = EGERGB(17, 34, 51);
    const ege::color_t bufferEdit = EGERGB(68, 85, 102);
    ege::setbkcolor(background);
    ege::cleardevice();
    ege::putpixel(3, 4, direct);

    ege::color_t* pixels = ege::getbuffer(static_cast<ege::PIMAGE>(nullptr));
    if (pixels == nullptr || pixels[4 * width + 3] != direct || ege::getpixel(3, 4) != direct) {
        return fail("putpixel/getpixel/getbuffer do not share one CPU surface");
    }

    pixels[7 * width + 9] = bufferEdit;
    if (ege::getpixel(9, 7) != bufferEdit) {
        return fail("a direct getbuffer write was not immediately observable");
    }

    const ege::color_t fill = EGERGB(120, 60, 30);
    ege::setfillcolor(fill);
    ege::bar(20, 10, 30, 20);
    if (ege::getpixel(25, 15) != fill) {
        return fail("native primitive drawing did not update the CPU surface");
    }

    ege::PIMAGE image = ege::newimage(13, 7);
    if (image == nullptr) {
        return fail("newimage failed");
    }
    ege::putpixel(5, 2, direct, image);
    const bool offscreenMatches = ege::getpixel(5, 2, image) == direct
        && ege::getbuffer(image)[2 * 13 + 5] == direct;
    ege::delimage(image);
    if (!offscreenMatches) {
        return fail("offscreen IMAGE is not CPU-authoritative");
    }
    testViewportPixels();
    if (ege_test::failures() != 0) {
        return fail("viewport pixel writes do not respect clipping and canvas bounds");
    }

    const std::filesystem::path artifactDir(EGE_TEST_ARTIFACT_DIR);
    std::filesystem::create_directories(artifactDir);
    const std::filesystem::path artifact = artifactDir / "ege-api-headless.png";
    if (ege::savepng(static_cast<ege::PCIMAGE>(nullptr), artifact.string().c_str(), false)
        != ege::grOk) {
        return fail("headless canvas could not be written to PNG");
    }
    if (!std::filesystem::is_regular_file(artifact)
        || std::filesystem::file_size(artifact) <= 64) {
        return fail("headless PNG artifact is missing or empty");
    }

    ege::PIMAGE decoded = ege::newimage(1, 1);
    const bool decodedMatches = decoded != nullptr
        && ege::getimage(decoded, artifact.string().c_str()) == ege::grOk
        && ege::getwidth(decoded) == width
        && ege::getheight(decoded) == height
        && ege::getpixel(3, 4, decoded) == direct
        && ege::getpixel(9, 7, decoded) == bufferEdit
        && ege::getpixel(25, 15, decoded) == fill;
    ege::delimage(decoded);
    if (!decodedMatches) {
        return fail("saved headless PNG did not preserve the rendered pixels");
    }

    ege::closegraph();
    std::cout << "EGE headless API smoke passed: " << artifact << '\n';
    return 0;
}
