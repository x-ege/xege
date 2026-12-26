#include <graphics.h>
#include <clocale>
#include <cstdio>
#include <string>
#include <algorithm>
#ifndef _WIN32
#include <locale.h>
#endif

namespace {
constexpr int Width = 360;
constexpr int Height = 64;
int failures = 0;

void check(bool condition, const char* message)
{
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

struct Canvas {
    ege::PIMAGE image = ege::newimage(Width, Height);
    Canvas()
    {
        ege::setbkcolor(BLACK, image);
        ege::cleardevice(image);
        ege::setfont(26, 0, L"Arial", image);
        ege::settextcolor(WHITE, image);
        ege::setcolor(WHITE, image);
        ege::setbkmode(TRANSPARENT, image);
    }
    ~Canvas() { ege::delimage(image); }
};

bool sameText(ege::PCIMAGE expected, ege::PCIMAGE actual)
{
    const auto* a = ege::getbuffer(expected);
    const auto* b = ege::getbuffer(actual);
    const auto marked = std::count_if(a, a + Width * Height,
        [](ege::color_t color) { return (color & 0xffffffu) != 0; });
    return marked > 20 && std::equal(a, a + Width * Height, b);
}

void compare(int kind, const wchar_t* expectedText, const wchar_t* format)
{
    Canvas expected;
    Canvas actual;
    if (kind == 0) ege::outtextxy(4, 4, expectedText, expected.image);
    if (kind == 1) ege::outtextrect(4, 4, Width - 8, Height - 8, expectedText, expected.image);
    if (kind == 2) ege::ege_outtextxy(4, 4, expectedText, expected.image);
    ege::settarget(actual.image);
    if (kind == 0) ege::xyprintf(4, 4, format, L"参数", 42);
    if (kind == 1) ege::rectprintf(4, 4, Width - 8, Height - 8, format, L"参数", 42);
    if (kind == 2) ege::ege_xyprintf(4, 4, format, L"参数", 42);
    ege::settarget(nullptr);
    check(sameText(expected.image, actual.image),
          kind == 0 ? "xyprintf Unicode pixels" :
          kind == 1 ? "rectprintf Unicode pixels" : "ege_xyprintf Unicode pixels");
}
}

int main()
{
    check(std::setlocale(LC_ALL, "C") != nullptr, "select C locale");
    const std::string ctype = std::setlocale(LC_CTYPE, nullptr);
    const std::string numeric = std::setlocale(LC_NUMERIC, nullptr);
#ifndef _WIN32
    locale_t threadLocale = uselocale((locale_t)0);
#endif

    for (int kind = 0; kind != 3; ++kind) {
        compare(kind, L"Formatted 中文 参数 42", L"Formatted 中文 %ls %d");
    }

#ifndef _WIN32
    {
        Canvas expected;
        Canvas actual;
        ege::outtextxy(4, 4, L"文本 UTF-8 中文 42", expected.image);
        ege::settarget(actual.image);
        // Native wide printf %s consumes a narrow string. An encoding
        // failure in the wide format or the argument must retry under
        // UTF-8 without changing the application's locale.
        ege::xyprintf(4, 4, L"文本 UTF-8 %s %d", u8"中文", 42);
        ege::settarget(nullptr);
        check(sameText(expected.image, actual.image), "wide printf UTF-8 narrow argument");
    }
    {
        Canvas actual;
        ege::settarget(actual.image);
        ege::xyprintf(4, 4, L"Previous text");
        ege::cleardevice(actual.image);
        const std::wstring tooLong(40000, L'x');
        ege::xyprintf(4, 4, L"%ls", tooLong.c_str());
        ege::settarget(nullptr);
        const auto* pixels = ege::getbuffer(actual.image);
        check(std::none_of(pixels, pixels + Width * Height,
                 [](ege::color_t color) { return (color & 0xffffffu) != 0; }),
              "oversized format is not rendered as stale text");
    }
    check(threadLocale == uselocale((locale_t)0), "thread locale unchanged");
#endif
    check(ctype == std::setlocale(LC_CTYPE, nullptr), "global LC_CTYPE unchanged");
    check(numeric == std::setlocale(LC_NUMERIC, nullptr), "global LC_NUMERIC unchanged");
    if (failures) return 1;
    std::puts("Wide formatting pixel contract passed");
    return 0;
}
