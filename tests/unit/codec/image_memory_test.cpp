#include "test_support.h"
#include "image.h"
#include "locked_save_file.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <io.h>
#include <memory>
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

void testPngStreamWriteFailures()
{
    IMAGE         source(3, 2);
    const color_t values[2][3] = {{0xff102030U, 0xff223344U, 0xff556677U}, {0xff89abcdU, 0xff123456U, 0xfffedcbaU}};
    if (!ege_test::writePixels(&source, values)) {
        return;
    }
    for (bool withAlpha : {false, true}) {
        ege_test::LockedSaveFile output;
        if (!output.locked) {
            continue;
        }
        std::unique_ptr<FILE, int (*)(FILE*)> file(std::fopen(output.path, "w+b"), std::fclose);
        if (!EGE_CHECK(file != nullptr) || !EGE_CHECK_EQ(std::setvbuf(file.get(), nullptr, _IONBF, 0), 0)) {
            continue;
        }
        const HANDLE nativeFile = reinterpret_cast<HANDLE>(_get_osfhandle(_fileno(file.get())));
        const char   marker     = 'x';
        EGE_CHECK_EQ(std::fwrite(&marker, 1, 1, file.get()), 0U);
        EGE_CHECK(std::ferror(file.get()) != 0);
        std::clearerr(file.get());

        const int   result      = source.savepngimg(file.get(), withAlpha);
        DWORD       handleFlags = 0;
        const BOOL  stillOpen   = GetHandleInformation(nativeFile, &handleFlags);
        const DWORD handleError = stillOpen ? ERROR_SUCCESS : GetLastError();
        if (!EGE_CHECK(stillOpen != 0)) {
            // Do not touch a FILE object if an implementation incorrectly closed it.
            if (handleError == ERROR_INVALID_HANDLE) {
                file.release();
            }
            continue;
        }
        EGE_CHECK_EQ(result, grIOerror);
        EGE_CHECK(std::ferror(file.get()) != 0);
        EGE_CHECK(output.empty());
        ege_test::checkPixels("PNG source after stream write failure", &source, values);

        if (!output.unlock()) {
            continue;
        }
        std::clearerr(file.get());
        if (!EGE_CHECK_EQ(std::fseek(file.get(), 0, SEEK_SET), 0)) {
            continue;
        }
        EGE_CHECK_EQ(source.savepngimg(file.get(), withAlpha), grOk);
        EGE_CHECK_EQ(std::ferror(file.get()), 0);
        EGE_CHECK_EQ(std::fclose(file.release()), 0);
        IMAGE decoded(1, 1);
        if (EGE_CHECK_EQ(getimage(&decoded, output.path), grOk)) {
            ege_test::checkPixels("PNG stream recovered and closed by caller", &decoded, values);
        }
    }
}

} // namespace

int main()
{
    testCopy();
    testMemoryDecode();
    testPngStreamWriteFailures();
    return ege_test::finish("internal.image_memory");
}
