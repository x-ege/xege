#include "test_support.h"
#include "image.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <vector>

extern "C" char*         getlogodata();
extern "C" unsigned long getlogodatasize();

namespace ege
{
// Internal loader used by the other backends. Compare it to the Windows stream loader.
graphics_errors getimage_from_memory_stb(PIMAGE image, const void* memory, long size);
} // namespace ege

namespace
{
using namespace ege;

void testCopy()
{
    IMAGE         original(3, 2), assigned;
    const color_t values[2][3] = {{0x80123456U, 0x01010101U, 0xff321000U}, {0U, 0xffffffffU, 0x88442211U}};
    if (!ege_test::writePixels(&original, values)) {
        return;
    }
    IMAGE copy(original);
    assigned = original;
    GdiFlush();
    putpixel(1, 1, 0, &original);
    ege_test::checkPixels("copy owns independent ARGB pixels", &copy, values);
    ege_test::checkPixels("assignment resizes and owns independent pixels", &assigned, values);
    putpixel(0, 0, 0, &assigned);
    ege_test::checkPixels("unmodified copy", &copy, values);
}

void testMemoryDecode()
{
    IMAGE native, portable;
    char  invalid[] = "not an image";
    EGE_CHECK_EQ(native.getimage(static_cast<void*>(nullptr), 10L), grParamError);
    EGE_CHECK_EQ(native.getimage(static_cast<void*>(invalid), 0L), grParamError);
    EGE_CHECK(native.getimage(static_cast<void*>(invalid), long(sizeof(invalid))) != grOk);
    EGE_CHECK_EQ(getimage_from_memory_stb(&portable, nullptr, 10), grParamError);
    EGE_CHECK_EQ(getimage_from_memory_stb(&portable, invalid, 0), grParamError);
    EGE_CHECK(getimage_from_memory_stb(&portable, invalid, sizeof(invalid)) != grOk);

    const long size = static_cast<long>(getlogodatasize());
    char*      data = getlogodata();
    if (!EGE_CHECK(data && size > 0)) {
        return;
    }
    std::vector<char> bytes(data, data + size);
    if (!EGE_CHECK_EQ(native.getimage(static_cast<void*>(bytes.data()), size), grOk) ||
        !EGE_CHECK_EQ(getimage_from_memory_stb(&portable, bytes.data(), size), grOk))
    {
        return;
    }
    EGE_CHECK(std::equal(bytes.begin(), bytes.end(), data));
    // Neither decoder may borrow the caller's encoded bytes.
    std::fill(bytes.begin(), bytes.end(), 0);
    const int width = native.getwidth(), height = native.getheight();
    if (!EGE_CHECK(width > 1 && height > 1)) {
        return;
    }
    const auto* a = ege_test::checkedBuffer("GDI+ memory", &native, width, height);
    const auto* b = ege_test::checkedBuffer("stb memory", &portable, width, height);
    if (!a || !b) {
        return;
    }
    const size_t  count      = static_cast<size_t>(width) * height;
    std::uint64_t difference = 0;
    size_t        opaque     = 0;
    for (size_t i = 0; i < count; ++i) {
        opaque += EGEGET_A(a[i]) == 255 && EGEGET_A(b[i]) == 255;
        for (int shift : {0, 8, 16}) {
            difference += std::abs(int((a[i] >> shift) & 255) - int((b[i] >> shift) & 255));
        }
    }
    EGE_CHECK_EQ(opaque, count);
    EGE_CHECK(std::count(a, a + count, a[0]) < count);
    // JPEG IDCT and chroma upsampling can differ slightly between decoders.
    EGE_CHECK(difference <= 3ULL * count * 3);
}

} // namespace

int main()
{
    testCopy();
    testMemoryDecode();
    return ege_test::finish("internal.image_memory");
}
