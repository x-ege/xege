#include "record.h"
#include "test_support.h"
#include "../unit/putimage/copy_sample.h"

#include <algorithm>
#include <chrono>
#include <exception>
#include <string>

namespace {

bool checkCopyPixels(const char* name, ege::PCIMAGE image, int width, int height)
{
    const auto* pixels = ege_test::checkedBuffer(name, image, width, height);
    if (!pixels) {
        return false;
    }
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const auto expected = ege_test::copyPixels[y % 3][x % 4];
            const auto actual = pixels[y * width + x];
            if (actual != expected) {
                std::cerr << name << " at (" << x << ',' << y << ") expected=0x"
                          << std::hex << expected << " actual=0x" << actual << std::dec << '\n';
                return false;
            }
        }
    }
    return true;
}

bool measureCopy(int width, int height, perf::Samples& samples)
{
    ege_test::Image source(width, height);
    ege_test::Image target(width, height);
    if (!ege_test::checkedBuffer("copy source", source.value, width, height) ||
        !ege_test::checkedBuffer("copy target", target.value, width, height)) {
        return false;
    }
    auto* sourcePixels = ege::getbuffer(source.value);
    if (!EGE_CHECK(sourcePixels != nullptr)) {
        return false;
    }
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            sourcePixels[y * width + x] = ege_test::copyPixels[y % 3][x % 4];
        }
    }
    const auto resetTarget = [&]() {
        auto* pixels = ege::getbuffer(target.value);
        if (!EGE_CHECK(pixels != nullptr)) {
            return false;
        }
        std::fill_n(pixels, width * height, EGERGB(7, 11, 19));
        return true;
    };
    if (!resetTarget()) {
        return false;
    }
    ege::putimage(target.value, 0, 0, source.value, SRCCOPY);
    if (!checkCopyPixels("copy target", target.value, width, height) ||
        !checkCopyPixels("copy source", source.value, width, height)) {
        return false;
    }
    for (int iteration = 0; iteration < perf::warmup; ++iteration) {
        if (!resetTarget()) {
            return false;
        }
        ege::putimage(target.value, 0, 0, source.value, SRCCOPY);
    }
    for (int batch = 0; batch < perf::batches; ++batch) {
        for (int iteration = 0; iteration < perf::iterations; ++iteration) {
            if (!resetTarget()) {
                return false;
            }
            const auto start = perf::Clock::now();
            ege::putimage(target.value, 0, 0, source.value, SRCCOPY);
            const auto end = perf::Clock::now();
            const auto elapsedNs = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
            if (elapsedNs <= 0) {
                std::cerr << "copy invalid duration at batch=" << batch + 1
                          << " iteration=" << iteration + 1 << '\n';
                return false;
            }
            samples[batch].elapsedNs += elapsedNs;
        }
        if (!checkCopyPixels("copy target", target.value, width, height) ||
            !checkCopyPixels("copy source", source.value, width, height)) {
            return false;
        }
    }
    return true;
}

} // namespace

int main(int argc, char** argv)
{
    if (argc != 3 || std::string(argv[1]) != "copy" ||
        (std::string(argv[2]) != "1080p" && std::string(argv[2]) != "4k")) {
        std::cerr << "Usage: ege_offscreen_benchmark copy {1080p|4k}\n";
        return 1;
    }
    try {
        const bool is4k = std::string(argv[2]) == "4k";
        perf::Samples samples{};
        if (!measureCopy(is4k ? 3840 : 1920, is4k ? 2160 : 1080, samples)) {
            std::cerr << argv[1] << ' ' << argv[2] << " failed; no record published\n";
            return 1;
        }
        return perf::writeRecord(argv[1], argv[2], samples) ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << argv[1] << ' ' << argv[2] << " failed: " << error.what() << '\n';
        return 1;
    }
}
