#include "test_support.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{

const ege::color_t alphaPixels[1][3] = {{0x00000000U, 0x80800000U, 0xff0000ffU}};
const ege::color_t bmpPixels[2][3] = {{0xffff0000U, 0xff00ff00U, 0xff0000ffU}, {0xffffff00U, 0xffff00ffU, 0xff00ffffU}};
const ege::color_t gifPixels[2][3] = {{0xff0000ffU, 0xffff0000U, 0xff00ff00U}, {0xff00ff00U, 0xffff0000U, 0xff0000ffU}};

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
    const ege::color_t* pixels = ege_test::checkedBuffer(input, image, width, height);
    if (!pixels) {
        return;
    }
    const ege::color_t center     = pixels[(height / 2) * width + width / 2];
    const ege::color_t channels[] = {EGEGET_R(center), EGEGET_G(center), EGEGET_B(center)};
    for (int channel = 0; channel < 3; ++channel) {
        if (!EGE_CHECK(channels[channel] >= 127 && channels[channel] <= 129)) {
            std::cerr << input << " center=(" << width / 2 << ',' << height / 2 << ") channel=" << "RGB"[channel]
                      << " expected=128 +/- 1 actual=" << channels[channel] << '\n';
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
        ege_test::saveComparison("codec", image.value, 3, 2, [](int x, int y) { return bmpPixels[y][x]; });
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
    const int       dimensions[][4] = {{48, 32, 48, 32}, {0, 32, 8, 32}, {48, 0, 48, 8}};
    for (const auto& size : dimensions) {
        if (load(image.value, "fixtures/gray.jpg", size[0], size[1])) {
            checkGray("scaled fixtures/gray.jpg", image.value, size[2], size[3]);
        }
    }
    if (!load(image.value, "fixtures/odd.bmp", 48, 32)) {
        return;
    }
    const ege::color_t* pixels = ege_test::checkedBuffer("scaled fixtures/odd.bmp", image.value, 48, 32);
    if (!pixels) {
        return;
    }

    const struct
    {
        int          x, y;
        ege::color_t color;
    } samples[] = {{4, 4, 0xffff0000U}, {43, 4, 0xff0000ffU}, {4, 27, 0xffffff00U}, {43, 27, 0xff00ffffU}};

    for (const auto& sample : samples) {
        const ege::color_t actual     = pixels[sample.y * 48 + sample.x];
        const ege::color_t channels[] = {EGEGET_R(actual), EGEGET_G(actual), EGEGET_B(actual)};
        const ege::color_t expected[] = {EGEGET_R(sample.color), EGEGET_G(sample.color), EGEGET_B(sample.color)};
        for (int channel = 0; channel < 3; ++channel) {
            const bool bright = expected[channel] == 255;
            if (!EGE_CHECK(bright ? channels[channel] >= 192 : channels[channel] <= 64)) {
                std::cerr << "scaled fixtures/odd.bmp at (" << sample.x << ',' << sample.y
                          << ") channel=" << "RGB"[channel] << " expected=" << (bright ? ">=192" : "<=64")
                          << " actual=" << channels[channel] << '\n';
            }
        }
    }
}

void testAlphaPngRoundTrip()
{
    ege_test::Image source(3, 1);
    ege_test::Image decoded(1, 1);
    const char*     output = "codec-alpha-roundtrip.png";
    if (!ege_test::writePixels(source.value, alphaPixels) || !ege_test::removeOutput(output)) {
        return;
    }
    const int saved = ege::savepng(source.value, output, true);
    if (!EGE_CHECK_EQ(saved, ege::grOk)) {
        std::cerr << "savepng output=" << output << " withAlphaChannel=true\n";
        return;
    }
    ege_test::checkPixels("PNG source after saving with Alpha", source.value, alphaPixels);
    if (load(decoded.value, output)) {
        ege_test::checkPixels("PNG round trip withAlphaChannel=true", decoded.value, alphaPixels);
    }
}

std::uint32_t littleEndian(const std::vector<unsigned char>& bytes, std::size_t offset, int count)
{
    std::uint32_t result = 0;
    for (int index = 0; index < count; ++index) {
        result |= static_cast<std::uint32_t>(bytes[offset + index]) << (8 * index);
    }
    return result;
}

void checkBmpFile(const char* path)
{
    std::ifstream input(path, std::ios::binary);
    if (!EGE_CHECK(input.is_open())) {
        std::cerr << "cannot read BMP output=" << path << '\n';
        return;
    }
    const std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    if (!EGE_CHECK(!input.bad()) || !EGE_CHECK(bytes.size() >= 54)) {
        std::cerr << path << " BMP header bytes=" << bytes.size() << '\n';
        return;
    }
    EGE_CHECK_EQ(littleEndian(bytes, 0, 2), 0x4d42U);
    EGE_CHECK_EQ(littleEndian(bytes, 2, 4), bytes.size());
    const std::size_t pixelOffset = littleEndian(bytes, 10, 4);
    const std::size_t headerSize  = littleEndian(bytes, 14, 4);
    if (!EGE_CHECK(headerSize >= 40) || !EGE_CHECK(headerSize <= bytes.size() - 14)) {
        std::cerr << path << " DIB header size=" << headerSize << " file size=" << bytes.size() << '\n';
        return;
    }
    EGE_CHECK_EQ(littleEndian(bytes, 18, 4), 3U);
    EGE_CHECK_EQ(littleEndian(bytes, 22, 4), 2U);
    EGE_CHECK_EQ(littleEndian(bytes, 26, 2), 1U);
    EGE_CHECK_EQ(littleEndian(bytes, 28, 2), 24U);
    EGE_CHECK_EQ(littleEndian(bytes, 30, 4), 0U);
    const std::uint32_t imageSize = littleEndian(bytes, 34, 4);
    if (!EGE_CHECK(imageSize == 0 || imageSize == 24)) {
        std::cerr << path << " BI_RGB image size expected=0 or 24 actual=" << imageSize << '\n';
    }
    if (!EGE_CHECK(pixelOffset >= 14 + headerSize) || !EGE_CHECK(pixelOffset <= bytes.size()) ||
        !EGE_CHECK(bytes.size() - pixelOffset >= 24))
    {
        std::cerr << path << " BMP pixel offset=" << pixelOffset << " file size=" << bytes.size() << '\n';
        return;
    }
    const unsigned char rows[2][9] = {{0, 255, 255, 255, 0, 255, 255, 255, 0}, {0, 0, 255, 0, 255, 0, 255, 0, 0}};
    for (int row = 0; row < 2; ++row) {
        for (int byte = 0; byte < 9; ++byte) {
            if (!EGE_CHECK_EQ(static_cast<unsigned int>(bytes[pixelOffset + row * 12 + byte]),
                    static_cast<unsigned int>(rows[row][byte])))
            {
                std::cerr << path << " stored bottom-up row=" << row << " BGR byte=" << byte << '\n';
            }
        }
    }
}

void testOddBmpRoundTrip()
{
    ege_test::Image source(3, 2);
    ege_test::Image decoded(1, 1);
    const char*     output = "codec-odd-roundtrip.bmp";
    if (!ege_test::writePixels(source.value, bmpPixels) || !ege_test::removeOutput(output)) {
        return;
    }
    const int saved = ege::savebmp(source.value, output, false);
    if (!EGE_CHECK_EQ(saved, ege::grOk)) {
        std::cerr << "savebmp output=" << output << " withAlphaChannel=false\n";
        return;
    }
    checkBmpFile(output);
    ege_test::checkPixels("BMP source after saving without Alpha", source.value, bmpPixels, 0x00ffffffU);
    if (load(decoded.value, output)) {
        ege_test::checkPixels("24-bit odd-width BMP round trip", decoded.value, bmpPixels, 0x00ffffffU);
    }
}

bool writeFile(const char* path, const unsigned char* bytes, std::size_t size)
{
    std::ofstream output(path, std::ios::binary | std::ios::trunc);
    if (output && size != 0) {
        output.write(reinterpret_cast<const char*>(bytes), static_cast<std::streamsize>(size));
    }
    output.close();
    if (!EGE_CHECK(!output.fail())) {
        std::cerr << "cannot create error input=" << path << '\n';
        return false;
    }
    return true;
}

void testErrorsAndRecovery()
{
    ege_test::Image     image(1, 1);
    const unsigned char signature[]  = {137, 80, 78, 71, 13, 10, 26, 10};
    const bool          emptyReady   = writeFile("codec-empty.png", nullptr, 0);
    const bool          corruptReady = writeFile("codec-corrupt.png", signature, sizeof(signature));

    const struct
    {
        const char* path;
        int         width, height, error;
        bool        exact, ready;
    } samples[] = {{"fixtures/not-present.png", 0, 0, ege::grFileNotFound, true, true},
        {"codec-empty.png", 0, 0, ege::grOk, false, emptyReady},
        {"codec-corrupt.png", 0, 0, ege::grOk, false, corruptReady},
        {"fixtures/alpha.png", -1, 1, ege::grParamError, true, true},
        {"fixtures/alpha.png", 1, -1, ege::grParamError, true, true}};

    for (const auto& sample : samples) {
        if (!sample.ready) {
            continue;
        }
        if (!load(image.value, "fixtures/alpha.png")) {
            continue;
        }
        ege_test::checkPixels("fixtures/alpha.png before decode failure", image.value, alphaPixels);
        const int before = ege_test::failures();
        const int result = ege::getimage(image.value, sample.path, sample.width, sample.height);
        if (sample.exact) {
            EGE_CHECK_EQ(result, sample.error);
        } else {
            EGE_CHECK(result != ege::grOk);
        }
        if (load(image.value, "fixtures/odd.bmp")) {
            ege_test::checkPixels("same target recovered with odd.bmp", image.value, bmpPixels, 0x00ffffffU);
        }
        if (ege_test::failures() != before) {
            std::cerr << "invalid input=" << sample.path << " requested size=" << sample.width << 'x' << sample.height
                      << " result=" << result << '\n';
        }
    }
}

#ifdef _WIN32
class LockedSaveFile final
{
public:
    LockedSaveFile()
    {
        if (!EGE_CHECK(GetTempFileNameA(".", "ege", 0, path) != 0)) {
            path[0] = '\0';
            return;
        }
        handle = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (!EGE_CHECK(handle != INVALID_HANDLE_VALUE)) {
            return;
        }
        locked = LockFileEx(handle, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0, 4096, 0, &overlap) != 0;
        EGE_CHECK(locked);
    }

    LockedSaveFile(const LockedSaveFile&)            = delete;
    LockedSaveFile& operator=(const LockedSaveFile&) = delete;

    ~LockedSaveFile()
    {
        if (locked) {
            UnlockFileEx(handle, 0, 4096, 0, &overlap);
        }
        if (handle != INVALID_HANDLE_VALUE) {
            CloseHandle(handle);
        }
        if (path[0] != '\0') {
            EGE_CHECK(DeleteFileA(path) != 0);
        }
    }

    bool unlock()
    {
        if (!EGE_CHECK(UnlockFileEx(handle, 0, 4096, 0, &overlap) != 0)) {
            return false;
        }
        locked = false;
        return true;
    }

    bool empty() const
    {
        LARGE_INTEGER size = {};
        return EGE_CHECK(GetFileSizeEx(handle, &size) != 0) && size.QuadPart == 0;
    }

    char path[MAX_PATH] = {};
    bool locked         = false;

private:
    HANDLE     handle  = INVALID_HANDLE_VALUE;
    OVERLAPPED overlap = {};
};

bool checkDeferredWriteFailure(const char* path)
{
    FILE* control = std::fopen(path, "wb");
    if (!EGE_CHECK(control != nullptr)) {
        return false;
    }
    char buffer[4096];
    if (!EGE_CHECK_EQ(std::setvbuf(control, buffer, _IOFBF, sizeof buffer), 0)) {
        std::fclose(control);
        return false;
    }
    const char marker[]      = "deferred write";
    const bool written       = EGE_CHECK_EQ(std::fwrite(marker, 1, sizeof marker - 1, control), sizeof marker - 1);
    const bool buffered      = EGE_CHECK_EQ(std::ferror(control), 0);
    const bool failedOnClose = EGE_CHECK(std::fclose(control) != 0);
    return written && buffered && failedOnClose;
}

void testFilenameCloseFailures()
{
    ege_test::Image source(3, 2);
    if (!ege_test::writePixels(source.value, bmpPixels)) {
        return;
    }
    for (bool png : {true, false}) {
        for (bool wide : {false, true}) {
            LockedSaveFile output;
            if (!output.locked || !checkDeferredWriteFailure(output.path)) {
                continue;
            }
            const std::wstring widePath(output.path, output.path + std::strlen(output.path));
            const auto         save = [&]() {
                if (png) {
                    return wide ? ege::savepng(source.value, widePath.c_str(), false) :
                                  ege::savepng(source.value, output.path, false);
                }
                return wide ? ege::savebmp(source.value, widePath.c_str(), false) :
                              ege::savebmp(source.value, output.path, false);
            };
            if (!EGE_CHECK_EQ(save(), ege::grIOerror)) {
                std::cerr << (png ? "PNG" : "BMP") << (wide ? " wide" : " narrow")
                          << " filename save ignored a deferred write failure\n";
            }
            EGE_CHECK(output.empty());
            ege_test::checkPixels("source after failed filename save", source.value, bmpPixels);
            if (!output.unlock() || !EGE_CHECK_EQ(save(), ege::grOk)) {
                continue;
            }
            if (!png) {
                checkBmpFile(output.path);
            }
            ege_test::Image decoded(1, 1);
            if (load(decoded.value, output.path)) {
                ege_test::checkPixels("filename save recovered after unlock", decoded.value, bmpPixels, 0x00ffffffU);
            }
        }
    }
}
#endif

} // namespace

int main()
{
    testIndependentDecoding();
    testScaledLoad();
    testAlphaPngRoundTrip();
    testOddBmpRoundTrip();
    testErrorsAndRecovery();
#ifdef _WIN32
    testFilenameCloseFailures();
#endif
    return ege_test::finish("api.codec");
}
