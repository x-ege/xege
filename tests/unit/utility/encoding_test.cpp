#include "test_support.h"
#include "encodeconv.h"

#include <string>

namespace
{

const wchar_t text[] = L"A\u4e2d\u6587Z";
const char    utf8[] = "A\xe4\xb8\xad\xe6\x96\x87Z";

void checkCodepage(unsigned int codepage, const char* bytes)
{
    ege::setcodepage(codepage);
    // Win32 mb2w/w2mb include the terminating NUL in the returned string.
    const std::wstring decoded = ege::mb2w(bytes);
    const std::string  encoded = ege::w2mb(text);
    if (!EGE_CHECK(std::wstring(decoded.c_str()) == text)) {
        std::cerr << "mb2w codepage=" << codepage << " expected=A U+4E2D U+6587 Z"
                  << " actual UTF-8=" << ege::w2utf8(decoded.c_str()) << '\n';
    }
    if (!EGE_CHECK_EQ(std::string(encoded.c_str()), bytes)) {
        std::cerr << "w2mb codepage=" << codepage << '\n';
    }
}

} // namespace

int main()
{
    const unsigned int original = ege::getcodepage();
    checkCodepage(EGE_CODEPAGE_UTF8, utf8);
    EGE_CHECK(ege::utf82w(utf8) == text);
    EGE_CHECK_EQ(ege::w2utf8(text), utf8);
    EGE_CHECK(ege::utf82w("\xc2"
                          "A") == L"\ufffdA");
#ifdef _WIN32
    checkCodepage(EGE_CODEPAGE_GB2312, "A\xd6\xd0\xce\xc4Z");
#else
    checkCodepage(EGE_CODEPAGE_ANSI, utf8);
#endif
    ege::setcodepage(original);
    return ege_test::finish("internal.utility");
}
