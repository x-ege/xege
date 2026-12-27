#include "test_support.h"

#include <algorithm>
#include <string>
#include <vector>

namespace
{
using namespace ege;
using Pixels            = std::vector<color_t>;
constexpr int     width = 320, height = 180;
const color_t     background = EGERGB(21, 36, 51);
constexpr wchar_t wide[]     = L"E\u4e2d\u6587 75%  ";
constexpr char    utf8[]     = "E\xe4\xb8\xad\xe6\x96\x87 75%  ";
constexpr char    gbk[]      = "E\xd6\xd0\xce\xc4 75%  ";

template <typename Draw> Pixels render(PIMAGE image, Draw draw)
{
    auto* pixels = getbuffer(image);
    std::fill_n(pixels, width * height, background);
    draw();
    GdiFlush();
    return Pixels(pixels, pixels + width * height);
}

struct Bounds
{
    int left = width, top = height, right = -1, bottom = -1;
};

Bounds checkInk(const Pixels& pixels)
{
    Bounds box;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (((pixels[y * width + x] ^ background) & 0xffffffU) != 0) {
                box.left   = std::min(box.left, x);
                box.right  = std::max(box.right, x);
                box.top    = std::min(box.top, y);
                box.bottom = std::max(box.bottom, y);
            }
        }
    }
    EGE_CHECK(box.right >= box.left && box.bottom >= box.top);
    return box;
}

void testCodePage(PIMAGE image, unsigned encoding, const char* narrow)
{
    setcodepage(encoding);
    EGE_CHECK_EQ(getcodepage(), encoding);
    EGE_CHECK_EQ(textwidth(narrow, image), textwidth(wide, image));
    EGE_CHECK_EQ(textheight(narrow, image), textheight(wide, image));

    const struct
    {
        int horizontal, vertical, x;
    } cases[] = {{LEFT_TEXT, TOP_TEXT, 12}, {CENTER_TEXT, CENTER_TEXT, 160}, {RIGHT_TEXT, BOTTOM_TEXT, 308}};

    for (const auto& layout : cases) {
        settextjustify(layout.horizontal, layout.vertical, image);
        const int x = layout.x;
        float     w = 0, h = 0, a = 0, b = 0;
        measuretext(wide, &w, &h, image);
        measuretext(narrow, &a, &b, image);
        EGE_CHECK(w > 0 && h > 0);
        EGE_CHECK_EQ(a, w);
        EGE_CHECK_EQ(b, h);
        const auto classic = render(image, [&] { outtextxy(x, 90, wide, image); });
        checkInk(classic);
        EGE_CHECK(classic == render(image, [&] { outtextxy(x, 90, narrow, image); }));
        const auto enhanced = render(image, [&] { ege_drawtext(wide, float(x), 90, image); });
        const auto ink      = checkInk(enhanced);
        EGE_CHECK(enhanced == render(image, [&] { ege_drawtext(narrow, float(x), 90, image); }));
        if (layout.horizontal == RIGHT_TEXT) {
            const auto trimmed =
                checkInk(render(image, [&] { ege_drawtext(L"E\u4e2d\u6587 75%", float(x), 90, image); }));
            EGE_CHECK(ink.left < trimmed.left);
            EGE_CHECK(ink.bottom < 90);
        }
    }
}

void testLongText(PIMAGE image)
{
    // MultiByteToWideChar includes the terminator in the 2048-code-unit buffer limit.
    // Right alignment keeps the last glyph visible even on a small image.
    setcodepage(CP_UTF8);
    settextjustify(RIGHT_TEXT, CENTER_TEXT, image);
    for (int units : {2047, 2048, 2049}) {
        const std::wstring wideText = std::wstring(units - 2, L' ') + L"\u4e2dW";
        const std::string  narrow   = std::string(units - 2, ' ') + "\xe4\xb8\xadW";
        const auto         expected = render(image, [&] { ege_drawtext(wideText.c_str(), 300, 90, image); });
        checkInk(expected);
        EGE_CHECK(expected == render(image, [&] { ege_drawtext(narrow.c_str(), 300, 90, image); }));
        const std::string changed = narrow.substr(0, narrow.size() - 1) + "i";
        EGE_CHECK(expected != render(image, [&] { ege_drawtext(changed.c_str(), 300, 90, image); }));
    }

    // A non-BMP scalar immediately before the last glyph covers a UTF-16 surrogate pair.
    const auto supplementary = render(image, [&] { ege_drawtext(L"X\U00020000W", 300, 90, image); });
    checkInk(supplementary);
    EGE_CHECK(supplementary == render(image, [&] { ege_drawtext("X\xf0\xa0\x80\x80W", 300, 90, image); }));
}

void testRectangle(PIMAGE image)
{
    setviewport(7, 5, 300, 160, 1, image);
    settextjustify(LEFT_TEXT, TOP_TEXT, image);
    const auto blank = render(image, [&] {
        outtextrect(0, 0, 0, 50, wide, image);
        outtextrect(0, 0, 80, -1, wide, image);
        outtextrect(0, 0, 80, 50, static_cast<const wchar_t*>(nullptr), image);
    });
    EGE_CHECK(std::count(blank.begin(), blank.end(), background) == width * height);
    int previous = -1;
    for (int v : {TOP_TEXT, CENTER_TEXT, BOTTOM_TEXT}) {
        settextjustify(LEFT_TEXT, v, image);
        const auto reference = render(image, [&] { outtextrect(10, 10, 240, 100, wide, image); });
        const auto bounds    = checkInk(reference);
        EGE_CHECK(bounds.top > previous);
        previous = bounds.top;
        EGE_CHECK(reference == render(image, [&] { outtextrect(10, 10, 240, 100, utf8, image); }));
    }
    settextjustify(CENTER_TEXT, CENTER_TEXT, image);
    const auto block = render(image, [&] { outtextrect(12, 10, 160, 40, L"1\n2\n3\n4\n5", image); });
    const auto ink   = checkInk(block);
    EGE_CHECK(ink.left >= 19 && ink.right < 179 && ink.top >= 15 && ink.bottom < 55);
    // Draw beyond the temporary text rectangle and across both viewport edges.
    setlinecolor(WHITE, image);
    const auto stroke = render(image, [&] { line(-7, 110, 313, 110, image); });
    for (int x = 0; x < width; ++x) {
        EGE_CHECK_EQ(stroke[115 * width + x] & 0xffffffU, ((x >= 7 && x < 300) ? WHITE : background) & 0xffffffU);
    }
    setviewport(0, 0, width, height, 1, image);
}

void testFontSelection(PIMAGE image)
{
    settextjustify(LEFT_TEXT, CENTER_TEXT, image);
    setfont(-24, 0, L"Arial", 900, 900, FW_NORMAL, false, false, false, image);
    const auto rotated = render(image, [&] { outtextxy(150, 120, L"A7", image); });
    checkInk(rotated);
    EGE_CHECK(rotated == render(image, [&] {
        moveto(150, 120, image);
        outtext("A7", image);
    }));
    // Compare each face with itself: the replacement chosen by Windows depends on the host.
    for (const wchar_t* face : {L"System", L"XEGE_missing_font_6328", L"Arial"}) {
        setfont(-22, 0, face, image);
        EGE_CHECK(textwidth(L"Sample", image) > 0);
        const auto expected = render(image, [&] { ege_drawtext(L"Sample", 20, 90, image); });
        checkInk(expected);
        EGE_CHECK(expected == render(image, [&] { ege_drawtext("Sample", 20, 90, image); }));
        LOGFONTW font = {};
        getfont(&font, image);
        EGE_CHECK_EQ(font.lfHeight, -22);
        EGE_CHECK_EQ(font.lfEscapement, 0);
    }
}
} // namespace

int main()
{
    ege_test::Image canvas(width, height);
    const auto      image = canvas.value;
    if (ege_test::checkedBuffer("encoded text", image, width, height)) {
        const auto previous = ege::getcodepage();
        ege::setbkmode(TRANSPARENT, image);
        ege::settextcolor(WHITE, image);
        ege::setfont(-22, 0, L"Arial", image);
        ege::ege_enable_aa(false, image);
        testCodePage(image, CP_UTF8, utf8);
        testCodePage(image, 936, gbk);
        testLongText(image);
        testRectangle(image);
        testFontSelection(image);
        ege::setcodepage(previous);
    }
    return ege_test::finish("api.text_encoding");
}
