#include <graphics.h>

#include <climits>
#include <cstddef>
#include <cstdio>
#include <random>

namespace {
int failures = 0;

void check(bool pass, const char* expression)
{
    if (!pass) {
        std::fprintf(stderr, "FAIL: %s\n", expression);
        ++failures;
    }
}
#define CHECK(expr) check((expr), #expr)
}

int main()
{
    // Without explicit reseeding, the historical default stream consumes
    // every standard MT19937 word, including its state boundaries.
    std::mt19937 default_reference(19650218u);
    for (int i = 0; i < 1250; ++i) {
        CHECK(ege::random() == default_reference());
    }

    const unsigned int known[] = {3499211612u, 581869302u, 3890346734u,
                                  3586334585u, 545404204u};
    CHECK(ege::randomize(5489u) == 5489u);
    for (auto value : known) CHECK(ege::random(0) == value);

    // The explicitly reseeded EGE 25.11 Windows stream skips the final word
    // of the first state batch (one-based call 624), exactly once. Compare
    // beyond subsequent boundaries and preserve the observed legacy values.
    const unsigned int seeds[] = {0u, 1u, 5489u, UINT_MAX, 19650218u};
    for (auto seed : seeds) {
        CHECK(ege::randomize(seed) == seed);
        std::mt19937 seeded_reference(seed);
        for (std::size_t i = 0; i < 4096; ++i) {
            if (i == std::mt19937::state_size - 1) {
                seeded_reference.discard(1);
            }
            const unsigned int actual = ege::random(0);
            CHECK(actual == seeded_reference());
            if (seed == 5489u) {
                if (i == 622) CHECK(actual == 2227348307u);
                if (i == 623) CHECK(actual == 4178893912u);
                if (i == 624) CHECK(actual == 610818241u);
            }
            if (seed == 1u && i == 623) CHECK(actual == 1104314680u);
        }
    }

    // All three public draw entry points consume the same stream, and
    // reseeding before the initial skip restarts the skip countdown.
    ege::randomize(0u);
    for (int i = 0; i < 100; ++i) ege::random(0);
    for (int repeat = 0; repeat < 2; ++repeat) {
        ege::randomize(5489u);
        std::mt19937 mixed_reference(5489u);
        for (std::size_t i = 0; i < 2000; ++i) {
            if (i == std::mt19937::state_size - 1) {
                mixed_reference.discard(1);
            }
            const unsigned int word = mixed_reference();
            const double fraction = double(word) / 4294967296.0;
            switch (i % 3) {
            case 0: CHECK(ege::random(0) == word); break;
            case 1: CHECK(ege::randomf() == fraction); break;
            case 2: CHECK(ege::random(UINT_MAX) ==
                          static_cast<unsigned int>(fraction * UINT_MAX)); break;
            }
        }
    }

    // Legacy Windows normalized each raw word by exactly 2^32, not
    // unsigned-long max; one raw word is consumed by each public call.
    ege::randomize(5489u);
    for (auto value : known) {
        const double actual = ege::randomf();
        CHECK(actual == double(value) / 4294967296.0);
        CHECK(actual >= 0.0 && actual < 1.0);
    }
    ege::randomize(5489u);
    for (auto value : known) {
        CHECK(ege::random(1000000u) ==
              static_cast<unsigned int>(double(value) / 4294967296.0 * 1000000u));
    }
    ege::randomize(5489u);
    for (auto value : known) {
        CHECK(ege::random(UINT_MAX) ==
              static_cast<unsigned int>(double(value) / 4294967296.0 * UINT_MAX));
    }

    // Mixed calls, reseed, and time-derived seed returned by randomize().
    const unsigned int seed = ege::randomize();
    const unsigned int raw = ege::random(0);
    const double fraction = ege::randomf();
    const unsigned int bounded = ege::random(100);
    CHECK(ege::randomize(seed) == seed);
    CHECK(ege::random(0) == raw);
    CHECK(ege::randomf() == fraction);
    CHECK(ege::random(100) == bounded);
    ege::randomize(12345u);
    unsigned int counts[16] = {};
    for (int i = 0; i < 4096; ++i) {
        const unsigned int pick = ege::random(16);
        CHECK(pick < 16);
        if (pick < 16) ++counts[pick];
    }
    for (auto count : counts) CHECK(count > 150 && count < 380);
    CHECK(ege::random(1) == 0);

    if (failures == 0) std::puts("Public random contract passed");
    return failures == 0 ? 0 : 1;
}
