#include "test_support.h"

#include <array>
#include <cmath>
#include <limits>
#include <vector>

namespace
{

const float tolerance = 1e-5f;
const float halfPi    = 1.57079632679489661923f;

void checkNear(const char* input, float actual, float expected)
{
    if (!EGE_CHECK(std::isfinite(actual) && std::fabs(actual - expected) <= tolerance)) {
        std::cerr << input << " expected=" << expected << " actual=" << actual << " tolerance=" << tolerance << '\n';
    }
}

void checkVector(const char* input, const ege::VECTOR3D& actual, const ege::VECTOR3D& expected)
{
    const float values[]         = {actual.x, actual.y, actual.z};
    const float expectedValues[] = {expected.x, expected.y, expected.z};
    for (std::size_t i = 0; i < 3; ++i) {
        if (!EGE_CHECK(std::isfinite(values[i]) && std::fabs(values[i] - expectedValues[i]) <= tolerance)) {
            std::cerr << input << " component=" << "xyz"[i] << " expected=" << expectedValues[i]
                      << " actual=" << values[i] << " tolerance=" << tolerance << '\n';
        }
    }
}

void testRandomSequences()
{
    const unsigned int            seed = 12345;
    std::array<unsigned int, 700> integers{};
    std::array<double, 700>       fractions{};
    EGE_CHECK_EQ(ege::randomize(seed), seed);
    bool hasDifferentValues = false;
    for (std::size_t i = 0; i < integers.size(); ++i) {
        integers[i]        = ege::random();
        hasDifferentValues = hasDifferentValues || integers[i] != integers[0];
        fractions[i]       = ege::randomf();
        if (!EGE_CHECK(std::isfinite(fractions[i]) && fractions[i] >= 0.0 && fractions[i] < 1.0)) {
            std::cerr << "randomf seed=" << seed << " index=" << i << " actual=" << fractions[i] << '\n';
        }
    }

    EGE_CHECK(hasDifferentValues);
    EGE_CHECK_EQ(ege::randomize(seed), seed);
    for (std::size_t i = 0; i < integers.size(); ++i) {
        if (!EGE_CHECK_EQ(ege::random(), integers[i])) {
            std::cerr << "random seed=" << seed << " index=" << i << '\n';
        }
        if (!EGE_CHECK_EQ(ege::randomf(), fractions[i])) {
            std::cerr << "randomf seed=" << seed << " index=" << i << '\n';
        }
    }

    const unsigned int bounds[] = {1, 2, 7, 1000000, std::numeric_limits<unsigned int>::max()};
    for (unsigned int bound : bounds) {
        EGE_CHECK_EQ(ege::randomize(seed), seed);
        bool varied = false;
        for (std::size_t i = 0; i < integers.size(); ++i) {
            const unsigned int value = ege::random(bound);
            integers[i]              = value;
            varied                   = varied || value != integers[0];
            if (!EGE_CHECK(value < bound)) {
                std::cerr << "random seed=" << seed << " index=" << i << " bound=" << bound << " actual=" << value
                          << '\n';
            }
        }
        if (bound > 1 && !EGE_CHECK(varied)) {
            std::cerr << "random seed=" << seed << " count=" << integers.size() << " bound=" << bound
                      << " expected=at least two distinct values actual=all values equal " << integers[0] << '\n';
        }
        EGE_CHECK_EQ(ege::randomize(seed), seed);
        for (std::size_t i = 0; i < integers.size(); ++i) {
            if (!EGE_CHECK_EQ(ege::random(bound), integers[i])) {
                std::cerr << "random replay seed=" << seed << " index=" << i << " bound=" << bound << '\n';
                break;
            }
        }
    }
}

void testVectorArithmetic()
{
    const ege::VECTOR3D x(1, 0, 0), y(0, 1, 0), z(0, 0, 1);
    const ege::VECTOR3D a(1, 2, 3), b(4, -2, 1);
    checkVector("default vector", ege::VECTOR3D(), ege::VECTOR3D(0, 0, 0));
    checkVector("addition", a + b, ege::VECTOR3D(5, 0, 4));
    checkVector("subtraction", a - b, ege::VECTOR3D(-3, 4, 2));
    checkVector("scaling", a * 2.0f, ege::VECTOR3D(2, 4, 6));
    checkNear("orthogonal dot product", x * y, 0);
    checkNear("dot product", a * b, 3);
    checkVector("cross product", x & y, z);
    checkVector("reverse cross product", y & x, ege::VECTOR3D(0, 0, -1));

    ege::VECTOR3D value  = a;
    value               += b;
    checkVector("compound addition", value, ege::VECTOR3D(5, 0, 4));
    value -= b;
    checkVector("compound subtraction", value, a);
    value *= -2.0f;
    checkVector("compound scaling", value, ege::VECTOR3D(-2, -4, -6));
    value  = x;
    value &= y;
    checkVector("compound cross product", value, z);

    value = ege::VECTOR3D(3, 4, 0);
    checkNear("magnitude", value.GetModule(), 5);
    checkNear("squared magnitude", value.GetSqrModule(), 25);
    value.SetModule(10);
    checkVector("set magnitude", value, ege::VECTOR3D(6, 8, 0));
    checkNear("scaled magnitude", value.GetModule(), 10);
    checkNear("orthogonal angle", ege::VECTOR3D::GetAngle(x, y), halfPi);
    checkNear("parallel angle", ege::VECTOR3D::GetAngle(x, x), 0);
}

void testVectorRotations()
{
    const ege::VECTOR3D x(1, 0, 0), y(0, 1, 0);
    ege::VECTOR3D       point = x;
    point.Rotate(halfPi, ege::VECTOR3D(0, 0, 2));
    checkVector("quarter turn around non-unit z", point, y);
    checkNear("rotated magnitude", point.GetModule(), 1);
    point.Rotate(-halfPi, 0, 0, 2);
    checkVector("inverse turn around z", point, x);
    checkNear("restored magnitude", point.GetModule(), 1);

    point.Rotate(y, x);
    checkVector("start-to-end quarter turn", point, y);
    point.Rotate(x, y);
    checkVector("start-to-end inverse turn", point, x);

    point = ege::VECTOR3D(2, 1, 0);
    ege::rotate_point3d_x(&point, halfPi);
    checkVector("point quarter turn around x", point, ege::VECTOR3D(2, 0, 1));
    ege::rotate_point3d_x(&point, -halfPi);
    checkVector("point inverse turn around x", point, ege::VECTOR3D(2, 1, 0));
    point = ege::VECTOR3D(0, 2, 1);
    ege::rotate_point3d_y(&point, halfPi);
    checkVector("point quarter turn around y", point, ege::VECTOR3D(1, 2, 0));
    ege::rotate_point3d_y(&point, -halfPi);
    checkVector("point inverse turn around y", point, ege::VECTOR3D(0, 2, 1));
    point = ege::VECTOR3D(1, 0, 2);
    ege::rotate_point3d_z(&point, halfPi);
    checkVector("point quarter turn around z", point, ege::VECTOR3D(0, 1, 2));
    ege::rotate_point3d_z(&point, -halfPi);
    checkVector("point inverse turn around z", point, ege::VECTOR3D(1, 0, 2));
}

void testCompressionRoundTrip(const char* stage)
{
    constexpr std::array<unsigned char, 31> payload = {{0, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233, 0, 7, 7, 7, 9,
        9, 9, 42, 42, 42, 42, 0, 255, 254, 253, 252, 251, 250}};
    const uint32_t                          bound   = ege::ege_compress_bound(static_cast<uint32_t>(payload.size()));
    if (!EGE_CHECK(bound > sizeof(uint32_t))) {
        return;
    }
    std::vector<unsigned char> compressed(bound);
    uint32_t                   compressedSize = bound;
    if (!EGE_CHECK_EQ(ege::ege_compress(
                          compressed.data(), &compressedSize, payload.data(), static_cast<uint32_t>(payload.size())),
            ege::grOk))
    {
        std::cerr << "compression stage=" << stage << '\n';
        return;
    }
    if (!EGE_CHECK(compressedSize > sizeof(uint32_t) && compressedSize <= bound)) {
        std::cerr << "compression stage=" << stage << " length=" << compressedSize << " bound=" << bound << '\n';
        return;
    }
    EGE_CHECK_EQ(ege::ege_uncompress_size(compressed.data(), compressedSize), payload.size());
    std::array<unsigned char, payload.size()> decoded{};
    uint32_t                                  decodedSize = static_cast<uint32_t>(decoded.size());
    if (!EGE_CHECK_EQ(ege::ege_uncompress(decoded.data(), &decodedSize, compressed.data(), compressedSize), ege::grOk))
    {
        std::cerr << "decompression stage=" << stage << '\n';
        return;
    }
    if (!EGE_CHECK_EQ(decodedSize, payload.size())) {
        return;
    }
    for (std::size_t i = 0; i < payload.size(); ++i) {
        if (!EGE_CHECK_EQ(static_cast<unsigned int>(decoded[i]), static_cast<unsigned int>(payload[i]))) {
            std::cerr << "decompression stage=" << stage << " byte=" << i << '\n';
        }
    }
}

void testCompressionErrors()
{
    unsigned char       output[32] = {};
    const unsigned char header[4]  = {31, 0, 0, 0};
    uint32_t            outputSize = sizeof(output);
    EGE_CHECK_EQ(ege::ege_compress(output, &outputSize, header, 0), ege::grParamError);
    EGE_CHECK_EQ(ege::ege_compress(nullptr, &outputSize, header, sizeof(header)), ege::grParamError);
    EGE_CHECK_EQ(ege::ege_compress(output, nullptr, header, sizeof(header)), ege::grParamError);
    EGE_CHECK_EQ(ege::ege_compress(output, &outputSize, nullptr, sizeof(header)), ege::grParamError);

    EGE_CHECK_EQ(ege::ege_uncompress_size(nullptr, sizeof(header)), 0U);
    EGE_CHECK_EQ(ege::ege_uncompress_size(header, 0), 0U);
    EGE_CHECK_EQ(ege::ege_uncompress_size(header, sizeof(header)), 0U);
    EGE_CHECK_EQ(ege::ege_uncompress(output, &outputSize, header, sizeof(header)), ege::grParamError);
    EGE_CHECK_EQ(outputSize, 0U);
    const unsigned char stream[5] = {31, 0, 0, 0, 0};
    outputSize                    = 0;
    EGE_CHECK_EQ(ege::ege_uncompress(output, &outputSize, stream, sizeof(stream)), ege::grParamError);
    EGE_CHECK_EQ(outputSize, 0U);
    outputSize = sizeof(output);
    EGE_CHECK_EQ(ege::ege_uncompress(nullptr, &outputSize, header, sizeof(header)), ege::grNullPointer);
    EGE_CHECK_EQ(outputSize, 0U);
    outputSize = sizeof(output);
    EGE_CHECK_EQ(ege::ege_uncompress(output, &outputSize, nullptr, sizeof(header)), ege::grNullPointer);
    EGE_CHECK_EQ(outputSize, 0U);
    EGE_CHECK_EQ(ege::ege_uncompress(output, nullptr, header, sizeof(header)), ege::grNullPointer);
}

void testCodepageState()
{
    const unsigned int original    = ege::getcodepage();
    const unsigned int codepages[] = {EGE_CODEPAGE_UTF8, EGE_CODEPAGE_GB2312, EGE_CODEPAGE_ANSI};
    for (unsigned int codepage : codepages) {
        ege::setcodepage(codepage);
        EGE_CHECK_EQ(ege::getcodepage(), codepage);
    }
    ege::setcodepage(original);
    EGE_CHECK_EQ(ege::getcodepage(), original);
}

} // namespace

int main()
{
    testRandomSequences();
    testVectorArithmetic();
    testVectorRotations();
    testCompressionRoundTrip("initial");
    testCompressionErrors();
    testCompressionRoundTrip("after invalid parameters");
    testCodepageState();
    return ege_test::finish("unit.utility");
}
