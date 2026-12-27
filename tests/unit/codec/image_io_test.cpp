#include "test_support.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

namespace
{
namespace fs = std::filesystem;
using ege::color_t;
using ege_test::checkPixels;
using ege_test::Image;

const color_t source[2][2] = {{0x80800000U, 0xff112233U}, {0x40004000U, 0xff334455U}};
const color_t opaque[2][2] = {{0xffff0000U, 0xff112233U}, {0xff00ff00U, 0xff334455U}};

void checkHeader(const fs::path& file, const char* bytes, std::size_t count)
{
    std::ifstream input(file, std::ios::binary);
    char          header[26];
    if (EGE_CHECK(input.read(header, sizeof(header)).good())) {
        EGE_CHECK(std::memcmp(header, bytes, count) == 0);
        if (count == 8) {
            // PNG IHDR color type 2 is RGB, 6 is RGBA.
            EGE_CHECK_EQ(int(header[25]), 2);
        } else {
            EGE_CHECK_EQ(int(header[14]), 108); // BMP V4 header with alpha masks
        }
    }
}

void testSaveAndLoad(const fs::path& dir)
{
    Image original(2, 2), decoded(1, 1);
    if (!ege_test::writePixels(original.value, source) || !EGE_CHECK(decoded.value != nullptr)) {
        return;
    }
    const auto bmp  = dir / L"\u56fe\u50cf.BmP";
    const auto png  = dir / "sample.PnG";
    const auto bare = dir / "no-extension";
    if (EGE_CHECK_EQ(ege::saveimage(original.value, bmp.c_str(), true), ege::grOk)) {
        checkHeader(bmp, "BM", 2);
        if (EGE_CHECK_EQ(ege::getimage(decoded.value, bmp.c_str()), ege::grOk)) {
            checkPixels("wide BMP with alpha", decoded.value, source);
        }
    }
    for (const auto& file : {png, bare}) {
        const auto path = file.string();
        if (EGE_CHECK_EQ(ege::saveimage(original.value, path.c_str()), ege::grOk)) {
            checkHeader(file, "\x89PNG\r\n\x1a\n", 8);
            if (EGE_CHECK_EQ(ege::getimage_pngfile(decoded.value, path.c_str()), ege::grOk)) {
                checkPixels("opaque PNG restores straight RGB", decoded.value, opaque);
            }
        }
    }
    checkPixels("source after BMP and PNG saves", original.value, source);

    EGE_CHECK_EQ(ege::saveimage(original.value, ""), ege::grParamError);
    EGE_CHECK_EQ(ege::saveimage(original.value, L""), ege::grParamError);
    EGE_CHECK_EQ(ege::saveimage(original.value, (dir / "absent" / "file.bmp").c_str()), ege::grIOerror);
    EGE_CHECK_EQ(ege::saveimage(original.value, (dir / "absent" / "file.png").c_str()), ege::grIOerror);
    EGE_CHECK_EQ(ege::getimage_pngfile(decoded.value, ""), ege::grParamError);
    EGE_CHECK_EQ(ege::getimage(decoded.value, L""), ege::grParamError);
    EGE_CHECK_EQ(ege::getimage(decoded.value, ""), ege::grParamError);
    EGE_CHECK(ege::getimage(decoded.value, "EGE_TEST_TYPE", "MISSING_RESOURCE") != ege::grOk);
    EGE_CHECK(ege::getimage(decoded.value, L"EGE_TEST_TYPE", L"MISSING_RESOURCE") != ege::grOk);

    // Overwrite the opaque file after the errors. A stale read would return opaque red and green.
    if (EGE_CHECK_EQ(ege::saveimage(original.value, png.c_str(), true), ege::grOk) &&
        EGE_CHECK_EQ(ege::getimage_pngfile(decoded.value, png.c_str()), ege::grOk))
    {
        checkPixels("PNG recovery with alpha", decoded.value, source);
    }
    fs::remove(bmp);
    fs::remove(png);
    fs::remove(bare);
}

void testResources(const fs::path& dir)
{
    // The resource is fixtures/alpha.png. Its three straight RGBA pixels are
    // transparent black, half-opaque red and opaque blue.
    const color_t expected[1][3] = {{0x00000000U, 0x80800000U, 0xff0000ffU}};
    Image         decoded(1, 1), reference(3, 1);
    if (!EGE_CHECK(decoded.value != nullptr) || !ege_test::writePixels(reference.value, expected)) {
        return;
    }
    const auto file = dir / "alpha.png";
    if (!EGE_CHECK_EQ(ege::savepng(reference.value, file.c_str(), true), ege::grOk)) {
        return;
    }

    for (bool wide : {false, true}) {
        auto load = [&](int w, int h) {
            return wide ? ege::getimage(decoded.value, L"EGE_TEST_TYPE", L"ALPHA", w, h) :
                          ege::getimage(decoded.value, "EGE_TEST_TYPE", "ALPHA", w, h);
        };
        EGE_CHECK_EQ(load(-1, 3), ege::grParamError);
        EGE_CHECK_EQ(load(2, -1), ege::grParamError);
        EGE_CHECK_EQ(load(65536, 65536), ege::grParamError);
        if (EGE_CHECK_EQ(load(0, 0), ege::grOk)) {
            checkPixels("unscaled PNG resource", decoded.value, expected);
        }
        // A zero axis preserves the source extent. Compare every scaled pixel
        // with the independently decoded PNG on disk, including premultiplied alpha.
        const int sizes[][4] = {{0, 4, 3, 4}, {9, 0, 9, 1}, {6, 3, 6, 3}, {3, 1, 3, 1}};
        for (const auto& s : sizes) {
            if (!EGE_CHECK_EQ(load(s[0], s[1]), ege::grOk) ||
                !EGE_CHECK_EQ(ege::getimage(reference.value, file.c_str(), s[0], s[1]), ege::grOk))
            {
                continue;
            }
            const auto* actual =
                ege_test::checkedBuffer(wide ? "wide resource" : "narrow resource", decoded.value, s[2], s[3]);
            const auto* pixels = ege_test::checkedBuffer("PNG on disk", reference.value, s[2], s[3]);
            if (actual && pixels) {
                for (int i = 0; i < s[2] * s[3]; ++i) {
                    EGE_CHECK_EQ(actual[i], pixels[i]);
                }
            }
        }
    }
    fs::remove(file);
}

void testFallback(const fs::path& file)
{
    // 2x2 ICO, one 32-bit DIB, bottom-up BGRA rows followed by a zero AND mask.
    // clang-format off
    const unsigned char icon[] = {
        0,0, 1,0, 1,0,
        2,2,0,0, 1,0, 32,0, 64,0,0,0, 22,0,0,0,
        40,0,0,0, 2,0,0,0, 4,0,0,0, 1,0, 32,0, 0,0,0,0, 16,0,0,0,
        0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0,
        255,0,0,255, 255,255,255,255,
        0,0,255,128, 0,255,0,64,
        0,0,0,0, 0,0,0,0
    };
    // clang-format on
    std::ofstream output(file, std::ios::binary);
    output.write(reinterpret_cast<const char*>(icon), sizeof(icon));
    output.close();
    Image decoded(1, 1);
    if (!EGE_CHECK(output.good()) || !EGE_CHECK(decoded.value != nullptr)) {
        return;
    }

    // stb_image cannot decode ICO. Exercise the Windows GDI+ fallback on both axes.
    const color_t colors[2][2] = {{0x80800000U, 0x40004000U}, {0xff0000ffU, 0xffffffffU}};
    // Compare all resampled channels to an independent PNG decode of the same image.
    const auto png = file.parent_path() / "reference.png";
    Image      original(2, 2), reference(1, 1);
    if (!ege_test::writePixels(original.value, colors) || !EGE_CHECK(reference.value != nullptr) ||
        !EGE_CHECK_EQ(ege::savepng(original.value, png.c_str(), true), ege::grOk))
    {
        return;
    }
    const int sizes[][4] = {{0, 0, 2, 2}, {8, 0, 8, 2}, {0, 4, 2, 4}, {8, 4, 8, 4}};
    for (const auto& size : sizes) {
        if (!EGE_CHECK_EQ(ege::getimage(decoded.value, file.c_str(), size[0], size[1]), ege::grOk)) {
            continue;
        }
        const int w = size[2], h = size[3];
        if (const auto* pixels = ege_test::checkedBuffer("ICO load", decoded.value, w, h)) {
            if (EGE_CHECK_EQ(ege::getimage(reference.value, png.c_str(), size[0], size[1]), ege::grOk)) {
                if (const auto* expected = ege_test::checkedBuffer("PNG reference", reference.value, w, h)) {
                    for (int i = 0; i < w * h; ++i) {
                        EGE_CHECK_EQ(pixels[i], expected[i]);
                    }
                }
            }
        }
    }
    fs::remove(png);
    EGE_CHECK_EQ(ege::getimage(decoded.value, file.c_str(), 65536, 65536), ege::grParamError);
    if (EGE_CHECK_EQ(ege::getimage(decoded.value, file.c_str()), ege::grOk)) {
        checkPixels("ICO recovery", decoded.value, colors);
    }
}

} // namespace

int main()
{
    const fs::path dir = "image-io-" + std::to_string(GetCurrentProcessId()) + "-" + std::to_string(GetTickCount());
    if (EGE_CHECK(fs::create_directory(dir))) {
        testSaveAndLoad(dir);
        testResources(dir);
        const auto file = dir / "sample.ico";
        testFallback(file);
        fs::remove(file);
        EGE_CHECK(fs::remove(dir));
    }
    return ege_test::finish("api.image_io");
}
