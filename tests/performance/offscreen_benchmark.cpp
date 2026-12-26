#include "record.h"
#include "test_support.h"
#include "../unit/putimage/copy_sample.h"

#include <algorithm>
#include <chrono>
#include <exception>
#include <string>

namespace
{

bool checkPixels(const char* name, ege::PCIMAGE image, int width, int height, bool alpha, bool source)
{
    const auto* pixels = ege_test::checkedBuffer(name, image, width, height);
    if (!pixels) {
        return false;
    }
    const ege::color_t mask       = alpha && !source ? 0x00ffffffU : 0xffffffffU;
    const ege::color_t alphaColor = source ? 0x80ff0000U : EGERGB(64, 0, 191);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const auto expected = (alpha ? alphaColor : ege_test::copyPixels[y % 3][x % 4]) & mask;
            const auto actual   = pixels[y * width + x] & mask;
            if (actual != expected) {
                std::cerr << name << " at (" << x << ',' << y << ") expected=0x" << std::hex << expected << " actual=0x"
                          << actual << std::dec << '\n';
                return false;
            }
        }
    }
    return true;
}

template <bool Alpha> bool measure(int width, int height, perf::Samples& samples)
{
    const char*     operation  = Alpha ? "alpha" : "copy";
    const auto      sourceName = std::string(operation) + " source";
    const auto      targetName = std::string(operation) + " target";
    ege_test::Image source(width, height);
    ege_test::Image target(width, height);
    if (!ege_test::checkedBuffer(sourceName.c_str(), source.value, width, height) ||
        !ege_test::checkedBuffer(targetName.c_str(), target.value, width, height))
    {
        return false;
    }
    auto* sourcePixels = ege::getbuffer(source.value);
    if (!EGE_CHECK(sourcePixels != nullptr)) {
        return false;
    }
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            sourcePixels[y * width + x] = Alpha ? 0x80ff0000U : ege_test::copyPixels[y % 3][x % 4];
        }
    }
    const auto resetTarget = [&]() {
        auto* pixels = ege::getbuffer(target.value);
        if (!EGE_CHECK(pixels != nullptr)) {
            return false;
        }
        std::fill_n(pixels, width * height, Alpha ? EGERGB(0, 0, 255) : EGERGB(7, 11, 19));
        return true;
    };
    const auto draw = [&]() {
        if constexpr (Alpha) {
            return ege::putimage_alphablend(target.value, source.value, 0, 0, 128, ege::COLORTYPE_ARGB32);
        } else {
            ege::putimage(target.value, 0, 0, source.value, SRCCOPY);
            return ege::grOk;
        }
    };
    const auto check = [&]() {
        return checkPixels(targetName.c_str(), target.value, width, height, Alpha, false) &&
            checkPixels(sourceName.c_str(), source.value, width, height, Alpha, true);
    };
    if (!resetTarget()) {
        return false;
    }
    if (!EGE_CHECK_EQ(draw(), ege::grOk) || !check()) {
        return false;
    }
    for (int iteration = 0; iteration < perf::warmup; ++iteration) {
        if (!resetTarget()) {
            return false;
        }
        if (!EGE_CHECK_EQ(draw(), ege::grOk)) {
            return false;
        }
    }
    for (int batch = 0; batch < perf::batches; ++batch) {
        for (int iteration = 0; iteration < perf::iterations; ++iteration) {
            if (!resetTarget()) {
                return false;
            }
            const auto start  = perf::Clock::now();
            const int  result = draw();
            const auto end    = perf::Clock::now();
            if (!EGE_CHECK_EQ(result, ege::grOk)) {
                return false;
            }
            const auto elapsedNs = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
            if (elapsedNs <= 0) {
                std::cerr << operation << " invalid duration at batch=" << batch + 1 << " iteration=" << iteration + 1
                          << '\n';
                return false;
            }
            samples[batch].elapsedNs += elapsedNs;
        }
        if (!check()) {
            return false;
        }
    }
    return true;
}

} // namespace

int main(int argc, char** argv)
{
    if (argc != 3 || (std::string(argv[1]) != "copy" && std::string(argv[1]) != "alpha") ||
        (std::string(argv[2]) != "1080p" && std::string(argv[2]) != "4k"))
    {
        std::cerr << "Usage: ege_offscreen_benchmark {copy|alpha} {1080p|4k}\n";
        return 1;
    }
    try {
        const bool    is4k = std::string(argv[2]) == "4k";
        perf::Samples samples{};
        const int     width = is4k ? 3840 : 1920, height = is4k ? 2160 : 1080;
        const bool    ok = std::string(argv[1]) == "alpha" ? measure<true>(width, height, samples) :
                                                             measure<false>(width, height, samples);
        if (!ok) {
            std::cerr << argv[1] << ' ' << argv[2] << " failed; no record published\n";
            return 1;
        }
        return perf::writeRecord(argv[1], argv[2], samples) ? 0 : 1;
    }
    catch (const std::exception& error) {
        std::cerr << argv[1] << ' ' << argv[2] << " failed: " << error.what() << '\n';
        return 1;
    }
}
