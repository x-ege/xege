#include "test_support.h"

#include <algorithm>
#include <vector>

namespace
{

using namespace ege;

constexpr int width = 200, height = 128;
const color_t background = EGERGB(14, 26, 40);
const color_t paper      = EGERGB(200, 65, 22);
using Pixels             = std::vector<color_t>;

template <typename Draw> Pixels render(PIMAGE image, Draw draw)
{
    auto* pixels = getbuffer(image);
    std::fill_n(pixels, width * height, background);
    draw();
    return Pixels(pixels, pixels + width * height);
}

void checkRegion(const Pixels& pixels, int left, int top, int right, int bottom)
{
    int changed = 0, outside = 0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const color_t value = pixels[y * width + x];
            if (x < left || x >= right || y < top || y >= bottom) {
                if (value != background && ++outside == 1) {
                    std::cerr << "text outside expected area at (" << x << ',' << y << ")\n";
                }
            } else {
                changed += ((value ^ background) & 0xffffffU) != 0;
            }
        }
    }
    EGE_CHECK_EQ(outside, 0);
    EGE_CHECK(changed > 0);
}

void testFonts(PIMAGE image)
{
    setfont(-22, 0, "Arial", 0, 0, FW_BOLD, true, false, true, image);
    LOGFONTW wide = {};
    getfont(&wide, image);
    EGE_CHECK_EQ(wide.lfHeight, -22);
    EGE_CHECK_EQ(wide.lfWeight, FW_BOLD);
    EGE_CHECK(wide.lfItalic && !wide.lfUnderline && wide.lfStrikeOut);
    wide.lfWeight    = FW_NORMAL;
    wide.lfUnderline = TRUE;
    setfont(&wide, image);

    LOGFONTA narrow = {};
    getfont(&narrow, image);
    EGE_CHECK_EQ(narrow.lfWeight, FW_NORMAL);
    EGE_CHECK(narrow.lfUnderline && narrow.lfItalic && narrow.lfStrikeOut);
    narrow.lfHeight = -30;
    setfont(&narrow, image);
    getfont(&wide, image);
    EGE_CHECK_EQ(wide.lfHeight, -30);
    EGE_CHECK_EQ(wide.lfWeight, FW_NORMAL);
    setfont(-22, 0, L"Arial", 0, 0, FW_NORMAL, false, false, false, image);
    getfont(&narrow, image);
    EGE_CHECK(!narrow.lfItalic && !narrow.lfUnderline && !narrow.lfStrikeOut);
}

void testMeasurements(PIMAGE image)
{
    EGE_CHECK_EQ(textwidth('8', image), textwidth(L"8", image));
    EGE_CHECK_EQ(textheight(L'8', image), textheight("8", image));
    EGE_CHECK_EQ(textwidth(L'8', image), textwidth("8", image));
    EGE_CHECK_EQ(textheight('8', image), textheight(L"8", image));

    float w = 0, h = 0;
    measuretext(L"8", &w, &h, image);
    EGE_CHECK(w > 0 && h > 0);
    float a = 0, b = 0;
    measuretext('8', &a, nullptr, image);
    measuretext(L'8', nullptr, &b, image);
    EGE_CHECK_EQ(a, w);
    EGE_CHECK_EQ(b, h);
    measuretext("8  ", &a, &b, image);
    EGE_CHECK(a > w);
    EGE_CHECK_EQ(b, h);
    measuretext("", &a, &b, image);
    EGE_CHECK_EQ(a, 0);
    EGE_CHECK_EQ(b, 0);
}

void testCharacterAndCursor(PIMAGE image)
{
    for (int vertical : {TOP_TEXT, CENTER_TEXT}) {
        settextjustify(LEFT_TEXT, vertical, image);
        const Pixels glyph = render(image, [&] { outtextxy(30, 50, L"8", image); });
        checkRegion(glyph, 24, 26, 70, 82);
        EGE_CHECK(render(image, [&] { outtextxy(30, 50, '8', image); }) == glyph);
        EGE_CHECK(render(image, [&] { outtextxy(30, 50, L'8', image); }) == glyph);
        EGE_CHECK(render(image, [&] {
            moveto(30, 50, image);
            outtext('8', image);
        }) == glyph);
        EGE_CHECK_EQ(getx(image), 30 + textwidth('8', image));
        EGE_CHECK_EQ(gety(image), 50);
        EGE_CHECK(render(image, [&] {
            moveto(30, 50, image);
            outtext(L'8', image);
        }) == glyph);
    }
    settextjustify(LEFT_TEXT, TOP_TEXT, image);
    const Pixels enhanced = render(image, [&] { ege_drawtext(L"8", 30, 50, image); });
    checkRegion(enhanced, 24, 44, 70, 82);
    EGE_CHECK(render(image, [&] { ege_outtextxy(30, 50, '8', image); }) == enhanced);
    EGE_CHECK(render(image, [&] { ege_outtextxy(30, 50, L'8', image); }) == enhanced);
}

void testRotatedText(PIMAGE image)
{
    setfont(-22, 12, L"Arial", 900, 900, FW_NORMAL, false, false, false, image);
    ege_transform_translate(5, 6, image);
    const Pixels rotated = render(image, [&] { ege_drawtext("888", 70, 100, image); });
    checkRegion(rotated, 70, 10, 110, 108);
    LOGFONTW font = {};
    getfont(&font, image);
    EGE_CHECK_EQ(font.lfWidth, 12);
    EGE_CHECK_EQ(font.lfEscapement, 900);
    const auto origin = ege_transform_calc(0, 0, image);
    EGE_CHECK_EQ(origin.x, 5);
    EGE_CHECK_EQ(origin.y, 6);
    ege_transform_reset(image);
}

void testBackground(PIMAGE image)
{
    // Disable ClearType overhang so that a space paints exactly its advance cell.
    setfont(-22, 0, "Arial", 0, 0, FW_NORMAL, false, false, false, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, NONANTIALIASED_QUALITY, DEFAULT_PITCH, image);
    setfontbkcolor(paper, image);
    const auto   drawSpace   = [&] { outtextxy(30, 20, ' ', image); };
    const Pixels transparent = render(image, drawSpace);
    EGE_CHECK(std::count(transparent.begin(), transparent.end(), background) == width * height);
    setbkmode(OPAQUE, image);
    const Pixels opaque = render(image, drawSpace);
    const int    w = textwidth(' ', image), h = textheight(' ', image);
    checkRegion(opaque, 30, 20, 30 + w, 20 + h);
    EGE_CHECK_EQ(
        std::count_if(opaque.begin(), opaque.end(), [](color_t c) { return ((c ^ paper) & 0xffffffU) == 0; }), w * h);
    setbkmode(TRANSPARENT, image);
}

void testFormatting(PIMAGE image)
{
    PIMAGE previous = gettarget();
    settarget(image);
    const Pixels basic = render(image, [&] { outtextxy(20, 12, "07%", image); });
    checkRegion(basic, 16, 8, 100, 50);
    EGE_CHECK(render(image, [] { xyprintf(20, 12, "%02d%%", 7); }) == basic);
    EGE_CHECK(render(image, [] { xyprintf(20, 12, L"%02d%%", 7); }) == basic);
    const Pixels enhanced = render(image, [&] { ege_drawtext("07%", 20, 12, image); });
    checkRegion(enhanced, 16, 8, 100, 50);
    EGE_CHECK(render(image, [] { ege_xyprintf(20, 12, "%02d%%", 7); }) == enhanced);
    EGE_CHECK(render(image, [] { ege_xyprintf(20, 12, L"%02d%%", 7); }) == enhanced);

    // Three lines exceed the rectangle. The next draw must escape its temporary clip.
    for (int align : {CENTER_TEXT, RIGHT_TEXT}) {
        settextjustify(align, BOTTOM_TEXT, image);
        const Pixels block = render(image, [&] { outtextrect(24, 16, 120, 42, "7\n8\n9", image); });
        checkRegion(block, 24, 16, 144, 58);
        EGE_CHECK(render(image, [] { rectprintf(24, 16, 120, 42, "%d\n%d\n%d", 7, 8, 9); }) == block);
        EGE_CHECK(render(image, [] { rectprintf(24, 16, 120, 42, L"%d\n%d\n%d", 7, 8, 9); }) == block);
    }
    settextjustify(LEFT_TEXT, TOP_TEXT, image);
    checkRegion(render(image, [&] { outtextxy(24, 80, L"8", image); }), 20, 76, 65, 115);
    settarget(previous);
}

} // namespace

int main()
{
    ege_test::Image canvas(width, height);
    const auto      image = canvas.value;
    if (ege_test::checkedBuffer("text drawing", image, width, height)) {
        setbkmode(TRANSPARENT, image);
        settextcolor(WHITE, image);
        ege_enable_aa(false, image);
        testFonts(image);
        testMeasurements(image);
        testCharacterAndCursor(image);
        testRotatedText(image);
        testBackground(image);
        testFormatting(image);
    }
    return ege_test::finish("api.text_drawing");
}
