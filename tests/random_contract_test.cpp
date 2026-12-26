#include <graphics.h>

#include <climits>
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
    // The historical default seed was 19650218. Seeded raw values follow
    // the standardized MT19937 sequence, regardless of LLP64/LP64 width.
    std::mt19937 default_reference(19650218u);
    CHECK(ege::random() == default_reference());

    const unsigned int known[] = {3499211612u, 581869302u, 3890346734u,
                                  3586334585u, 545404204u};
    CHECK(ege::randomize(5489u) == 5489u);
    for (auto value : known) CHECK(ege::random(0) == value);

    // The legacy explicit reseed path skipped its first 624th value.
    // Contract now follows the standard sequence continuously, including
    // its first two state boundaries (and remains reproducible after reseed).
    ege::randomize(5489u);
    std::mt19937 seeded_reference(5489u);
    for (int i = 0; i < 1250; ++i) {
        const unsigned int actual = ege::random(0);
        CHECK(actual == seeded_reference());
        if (i == 623) CHECK(actual == 4020325887u);
        if (i == 624) CHECK(actual == 4178893912u);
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
