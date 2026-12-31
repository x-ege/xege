/*
 * EGE (Easy Graphics Engine)
 * Public random-number API implemented using the C++ standard library.
 */

#include "ege_head.h"
#include "ege_common.h"

#include <cstddef>
#include <ctime>
#include <random>

namespace ege
{
namespace
{
// Preserve the historical EGE default seed without maintaining a copied
// random-engine implementation.
std::mt19937 engine(19650218u);

// Unlike default construction, reseeding in EGE 25.11 advanced through the
// first state batch one word early. Skip its final word once, so saved Windows
// seeds produce the same values on all native backends.
std::size_t drawsUntilLegacySkip = 0;
}

void mtsrand(uint32_t seed)
{
    engine.seed(seed);
    drawsUntilLegacySkip = std::mt19937::state_size;
}

uint32_t mtirand()
{
    if (drawsUntilLegacySkip != 0 && --drawsUntilLegacySkip == 0) {
        engine.discard(1);
    }
    return static_cast<uint32_t>(engine());
}

double mtdrand()
{
    // MT19937 returns a 32-bit value on every platform. Dividing by 2^32
    // preserves Win32/Win64 [0,1) normalization. Unsigned long is 64 bits
    // on LP64 hosts and must not set this scale.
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
