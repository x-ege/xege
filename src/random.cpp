/*
 * EGE (Easy Graphics Engine)
 * Public random-number API implemented using the C++ standard library.
 */

#include "ege_head.h"
#include "ege_common.h"

#include <ctime>
#include <random>

namespace ege
{
namespace
{
// Preserve the historical EGE default seed and the standardized MT19937
// sequence without maintaining a copied random-engine implementation.
std::mt19937 engine(19650218u);
}

void mtsrand(uint32_t seed)
{
    engine.seed(seed);
}

uint32_t mtirand()
{
    return static_cast<uint32_t>(engine());
}

double mtdrand()
{
    // MT19937 returns a 32-bit value on every platform. Dividing by 2^32
    // preserves Win32/Win64 [0,1) normalization; explicitly reseeded
    // legacy sequences skipped a word at the first 624-value boundary,
    // whereas the standardized engine returns consecutive words.
    // Unsigned long is 64 bits on LP64 hosts and must not set this scale.
    return static_cast<double>(mtirand()) / 4294967296.0;
}

uint32_t randomize()
{
    static uint32_t increment = 0;
    const uint32_t seed = static_cast<uint32_t>(std::time(nullptr)) + increment++;
    mtsrand(seed);
    return seed;
}

uint32_t randomize(uint32_t seed)
{
    mtsrand(seed);
    return seed;
}

unsigned int random(unsigned int n)
{
    if (n == 0) return mtirand();
    return static_cast<unsigned int>(mtdrand() * n);
}

double randomf()
{
    return mtdrand();
}

} // namespace ege
