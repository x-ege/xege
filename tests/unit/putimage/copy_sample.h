#pragma once

#include <graphics.h>

namespace ege {
namespace test {

inline constexpr color_t copyPixels[3][4] = {
    {EGERGB(255, 0, 0), EGERGB(31, 47, 63), EGERGB(71, 83, 97), EGERGB(0, 255, 0)},
    {EGERGB(103, 109, 127), EGERGB(255, 255, 255), EGERGB(131, 149, 157), EGERGB(163, 173, 181)},
    {EGERGB(0, 0, 255), EGERGB(191, 199, 211), EGERGB(223, 227, 239), EGERGB(255, 255, 0)}
};

} // namespace test
} // namespace ege
