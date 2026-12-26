#pragma once

#include "../common/test_support.h"

#include <cstdint>
#include <filesystem>
#include <string>

namespace ege {
namespace test {

inline std::uint64_t checksum(ege::PCIMAGE image)
{
    const int width = ege::getwidth(image);
    const int height = ege::getheight(image);
    const ege::color_t* pixels = ege::getbuffer(image);
    std::uint64_t hash = 1469598103934665603ULL;
    for (int index = 0; index < width * height; ++index) {
        hash ^= static_cast<std::uint32_t>(pixels[index]);
        hash *= 1099511628211ULL;
    }
    return hash;
}

inline int countPixels(ege::PCIMAGE image, ege::color_t color)
{
    const int width = ege::getwidth(image);
    const int height = ege::getheight(image);
    const ege::color_t* pixels = ege::getbuffer(image);
    int result = 0;
    for (int index = 0; index < width * height; ++index) {
        result += pixels[index] == color;
    }
    return result;
}

inline std::filesystem::path artifacts()
{
#ifdef EGE_TEST_ARTIFACT_DIR
    const std::filesystem::path output(EGE_TEST_ARTIFACT_DIR);
#else
    const std::filesystem::path output = std::filesystem::current_path() / "test-artifacts";
#endif
    std::filesystem::create_directories(output);
    return output;
}

} // namespace test
} // namespace ege
