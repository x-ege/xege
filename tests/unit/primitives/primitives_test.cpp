#include "test_support.h"

#include <algorithm>

namespace
{

const int          kSize       = 32;
const ege::color_t kRgb        = 0x00FFFFFFU;
const ege::color_t kBackground = EGERGB(7, 11, 19);
const ege::color_t kLine       = EGERGB(231, 76, 60);
const ege::color_t kFill       = EGERGB(46, 204, 113);
const ege::color_t kOtherFill  = EGERGB(52, 152, 219);

bool prepare(ege::PIMAGE image)
{
    if (!EGE_CHECK(image != nullptr) || !EGE_CHECK_EQ(ege::getwidth(image), kSize) ||
        !EGE_CHECK_EQ(ege::getheight(image), kSize) || !EGE_CHECK(ege::getbuffer(image) != nullptr))
    {
        return false;
    }
    ege::setbkcolor(kBackground, image);
    ege::cleardevice(image);
    ege::ege_enable_aa(false, image);
    ege::setlinecolor(kLine, image);
    ege::setlinestyle(ege::SOLID_LINE, 0, 1, image);
    ege::setfillstyle(ege::SOLID_FILL, kFill, image);
    ege::setwritemode(R2_COPYPEN, image);
    return true;
}

void checkRgbAt(const char* input, ege::PCIMAGE image, int x, int y, ege::color_t expected)
{
    const ege::color_t* pixels = ege::getbuffer(image);
    if (!EGE_CHECK(pixels != nullptr)) {
        return;
    }
    const ege::color_t actual = pixels[y * kSize + x] & kRgb;
    if (actual != (expected & kRgb)) {
        std::cerr << input << " RGB at (" << x << ',' << y << "): ";
        EGE_CHECK_EQ(actual, expected & kRgb);
    }
}

void checkOutlineNear(const char* input, ege::PCIMAGE image, int x, int y)
{
    int                 count  = 0;
    const ege::color_t* pixels = ege::getbuffer(image);
    if (!EGE_CHECK(pixels != nullptr)) {
        return;
    }
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            count += (pixels[(y + dy) * kSize + x + dx] & kRgb) == (kLine & kRgb);
        }
    }
    if (count == 0) {
        std::cerr << input << " missing outline in 3x3 region around (" << x << ',' << y << "): ";
        EGE_CHECK(count > 0);
    }
}

void checkOutside(const char* input, ege::PCIMAGE image, int left, int top, int right, int bottom)
{
    const ege::color_t* pixels = ege::getbuffer(image);
    if (!EGE_CHECK(pixels != nullptr)) {
        return;
    }
    int differences = 0;
    for (int y = 0; y < kSize; ++y) {
        for (int x = 0; x < kSize; ++x) {
            if (x >= left && x < right && y >= top && y < bottom) {
                continue;
            }
            const ege::color_t actual = pixels[y * kSize + x];
            if (actual == kBackground) {
                continue;
            }
            ++differences;
            if (differences == 1) {
                std::cerr << input << " unchanged ARGB32 at (" << x << ',' << y << ") expected=0x" << std::hex
                          << kBackground << " actual=0x" << actual << std::dec << '\n';
            }
        }
    }
    EGE_CHECK_EQ(differences, 0);
}

void testAxisLines()
{
    for (int vertical = 0; vertical < 2; ++vertical) {
        ege_test::Image image(kSize, kSize);
        if (!prepare(image.value)) {
            return;
        }
        const char* input = vertical ? "line(4,2,4,12)" : "line(2,4,12,4)";
        if (vertical) {
            ege::line(4, 2, 4, 12, image.value);
        } else {
            ege::line(2, 4, 12, 4, image.value);
        }
        for (int along = 3; along < 12; ++along) {
            for (int across = 3; across <= 5; ++across) {
                checkRgbAt(input, image.value, vertical ? across : along, vertical ? along : across,
                    across == 4 ? kLine : kBackground);
            }
        }
        checkOutside(input, image.value, vertical ? 3 : 1, vertical ? 1 : 3, vertical ? 6 : 14, vertical ? 14 : 6);
    }
}

void testRectangles()
{
    for (int filled = 0; filled < 2; ++filled) {
        ege_test::Image image(kSize, kSize);
        if (!prepare(image.value)) {
            return;
        }
        const char* input = filled ? "bar(6,7,26,25)" : "rectangle(6,7,26,25)";
        if (filled) {
            ege::bar(6, 7, 26, 25, image.value);
            ege::color_t expected[kSize][kSize];
            for (int y = 0; y < kSize; ++y) {
                for (int x = 0; x < kSize; ++x) {
                    expected[y][x] = x >= 6 && x < 26 && y >= 7 && y < 25 ? kFill : kBackground;
                }
            }
            ege_test::checkPixels(input, image.value, expected, kRgb);
            checkOutside(input, image.value, 6, 7, 26, 25);
        } else {
            ege::rectangle(6, 7, 26, 25, image.value);
            checkOutlineNear(input, image.value, 16, 7);
            checkOutlineNear(input, image.value, 16, 25);
            checkOutlineNear(input, image.value, 6, 16);
            checkOutlineNear(input, image.value, 26, 16);
            checkOutside(input, image.value, 5, 6, 28, 27);
        }
        checkRgbAt(input, image.value, 16, 16, filled ? kFill : kBackground);
    }
}

void testCirclesAndEllipses()
{
    for (int ellipse = 0; ellipse < 2; ++ellipse) {
        const int radiusX = ellipse ? 10 : 8;
        const int radiusY = ellipse ? 5 : 8;
        for (int filled = 0; filled < 2; ++filled) {
            ege_test::Image image(kSize, kSize);
            if (!prepare(image.value)) {
                return;
            }
            const char* input = ellipse ? (filled ? "fillellipse(16,16,10,5)" : "ellipse(16,16,0,360,10,5)") :
                                          (filled ? "fillcircle(16,16,8)" : "circle(16,16,8)");
            if (ellipse) {
                if (filled) {
                    ege::fillellipse(16, 16, radiusX, radiusY, image.value);
                } else {
                    ege::ellipse(16, 16, 0, 360, radiusX, radiusY, image.value);
                }
            } else if (filled) {
                ege::fillcircle(16, 16, radiusX, image.value);
            } else {
                ege::circle(16, 16, radiusX, image.value);
            }
            checkOutlineNear(input, image.value, 16 - radiusX, 16);
            checkOutlineNear(input, image.value, 16 + radiusX, 16);
            checkOutlineNear(input, image.value, 16, 16 - radiusY);
            checkOutlineNear(input, image.value, 16, 16 + radiusY);
            const ege::color_t inside = filled ? kFill : kBackground;
            checkRgbAt(input, image.value, 16, 16, inside);
            checkRgbAt(input, image.value, 12, 16, inside);
            checkRgbAt(input, image.value, 20, 16, inside);
            checkRgbAt(input, image.value, 16, 14, inside);
            checkRgbAt(input, image.value, 16, 18, inside);
            checkRgbAt(input, image.value, ellipse ? 7 : 9, ellipse ? 12 : 9, kBackground);
            checkOutside(input, image.value, 15 - radiusX, 15 - radiusY, 18 + radiusX, 18 + radiusY);
            if (!ellipse && filled) {
                // The one-pixel stroke straddles the circle. Edge rounding is backend-specific.
                ege_test::saveComparison("primitives", image.value, kSize, kSize, [](int x, int y) {
                    const double dx = x + 0.5 - 16, dy = y + 0.5 - 16;
                    const double r2 = dx * dx + dy * dy;
                    return r2 < 7.5 * 7.5 ? kFill : r2 < 8.5 * 8.5 ? kLine : kBackground;
                });
            }
        }
    }
}

void testTriangle()
{
    const int points[] = {4, 4, 24, 4, 14, 24};
    for (int filled = 0; filled < 2; ++filled) {
        ege_test::Image image(kSize, kSize);
        if (!prepare(image.value)) {
            return;
        }
        const char* input = filled ? "fillpoly triangle=(4,4),(24,4),(14,24)" : "polygon triangle=(4,4),(24,4),(14,24)";
        if (filled) {
            ege::fillpoly(3, points, image.value);
        } else {
            ege::polygon(3, points, image.value);
        }
        checkOutlineNear(input, image.value, 14, 4);
        checkOutlineNear(input, image.value, 9, 14);
        checkOutlineNear(input, image.value, 19, 14);
        checkRgbAt(input, image.value, 14, 10, filled ? kFill : kBackground);
        checkRgbAt(input, image.value, 14, 18, filled ? kFill : kBackground);
        checkRgbAt(input, image.value, 5, 23, kBackground);
        checkOutside(input, image.value, 3, 3, 26, 26);
    }
}

void testPenAndFillChanges()
{
    ege_test::Image image(kSize, kSize);
    if (!prepare(image.value)) {
        return;
    }
    ege::setlinewidth(5.0f, image.value);
    ege::line(4, 8, 28, 8, image.value);
    for (int y = 6; y <= 10; ++y) {
        checkRgbAt("setlinewidth(5) after setlinecolor", image.value, 16, y, kLine);
    }
    checkRgbAt("setlinewidth(5)", image.value, 16, 5, kBackground);
    checkRgbAt("setlinewidth(5)", image.value, 16, 11, kBackground);
    ege::setlinewidth(1.0f, image.value);
    ege::line(4, 16, 28, 16, image.value);
    checkRgbAt("setlinewidth(1) restored", image.value, 16, 16, kLine);
    checkRgbAt("setlinewidth(1) restored", image.value, 16, 15, kBackground);
    checkRgbAt("setlinewidth(1) restored", image.value, 16, 17, kBackground);

    ege_test::Image styles(kSize, kSize);
    if (!prepare(styles.value)) {
        return;
    }
    ege::color_t expected[kSize][kSize];
    for (auto& row : expected) {
        std::fill_n(row, kSize, kBackground);
    }
    ege::setlinestyle(ege::NULL_LINE, 0, 1, styles.value);
    ege::line(4, 24, 28, 24, styles.value);
    ege::rectangle(4, 4, 14, 14, styles.value);
    ege_test::checkPixels("NULL_LINE line and rectangle", styles.value, expected);
    ege::bar(4, 4, 14, 14, styles.value);
    checkRgbAt("bar ignores NULL_LINE", styles.value, 8, 8, kFill);
    ege::setfillcolor(kOtherFill, styles.value);
    ege::bar(18, 4, 28, 14, styles.value);
    checkRgbAt("setfillcolor replaces solid fill", styles.value, 22, 8, kOtherFill);
    EGE_CHECK_EQ(ege::getfillcolor(styles.value), kOtherFill);
    EGE_CHECK_EQ(ege::getlinecolor(styles.value), kLine);
    ege::setlinestyle(ege::SOLID_LINE, 0, 1, styles.value);
    ege::line(4, 24, 28, 24, styles.value);
    checkRgbAt("SOLID_LINE restored after fill change", styles.value, 16, 24, kLine);
}

void testClipping()
{
    ege_test::Image image(kSize, kSize);
    if (!prepare(image.value)) {
        return;
    }
    ege::color_t  expected[kSize][kSize];
    ege::color_t* pixels = ege::getbuffer(image.value);
    if (!EGE_CHECK(pixels != nullptr)) {
        return;
    }
    for (int y = 0; y < kSize; ++y) {
        for (int x = 0; x < kSize; ++x) {
            expected[y][x]        = EGERGB(40 + x, 64 + y, 12 + (x + y) % 15);
            pixels[y * kSize + x] = expected[y][x];
        }
    }
    ege::setviewport(8, 9, 24, 25, 1, image.value);
    ege::bar(-4, -4, 20, 7, image.value);
    ege::line(-4, 12, 20, 12, image.value);
    ege::setviewport(0, 0, kSize, kSize, 1, image.value);
    const ege::color_t* actual = ege::getbuffer(static_cast<ege::PCIMAGE>(image.value));
    if (!EGE_CHECK(actual != nullptr)) {
        return;
    }
    for (int y = 0; y < kSize; ++y) {
        for (int x = 0; x < kSize; ++x) {
            const bool         filled  = x >= 8 && x < 24 && y >= 9 && y < 16;
            const bool         stroked = x >= 8 && x < 24 && y == 21;
            const ege::color_t color   = filled ? kFill : stroked ? kLine : expected[y][x];
            // GDI drawing only guarantees RGB. Untouched pixels must keep all four channels.
            const ege::color_t mask = filled || stroked ? kRgb : 0xffffffffU;
            if (!EGE_CHECK_EQ(actual[y * kSize + x] & mask, color & mask)) {
                std::cerr << "viewport=(8,9,24,25) clipped bar and line at (" << x << ',' << y << ")\n";
                return;
            }
        }
    }
}

void testXorAndRawPixel()
{
    ege_test::Image image(kSize, kSize);
    if (!prepare(image.value)) {
        return;
    }
    ege::setwritemode(R2_XORPEN, image.value);
    ege::line(2, 4, 12, 4, image.value);
    for (int x = 3; x < 12; ++x) {
        checkRgbAt("XOR first pass", image.value, x, 4, kBackground ^ kLine);
        checkRgbAt("XOR first pass above", image.value, x, 3, kBackground);
        checkRgbAt("XOR first pass below", image.value, x, 5, kBackground);
    }
    checkRgbAt("XOR before start", image.value, 0, 4, kBackground);
    checkRgbAt("XOR after end", image.value, 16, 4, kBackground);
    ege::line(2, 4, 12, 4, image.value);
    ege::color_t expected[kSize][kSize];
    for (auto& row : expected) {
        std::fill_n(row, kSize, kBackground);
    }
    ege_test::checkPixels("XOR second pass restores canvas", image.value, expected, kRgb);
    ege::setwritemode(R2_COPYPEN, image.value);
    ege::line(2, 8, 12, 8, image.value);
    checkRgbAt("COPYPEN restored", image.value, 6, 8, kLine);

    ege_test::Image raw(kSize, kSize);
    if (!prepare(raw.value)) {
        return;
    }
    ege::setwritemode(R2_XORPEN, raw.value);
    ege::putpixel(6, 4, kOtherFill, raw.value);
    expected[4][6] = kOtherFill;
    ege_test::checkPixels("putpixel ignores R2_XORPEN", raw.value, expected);
}

} // namespace

int main()
{
    testAxisLines();
    testRectangles();
    testCirclesAndEllipses();
    testTriangle();
    testPenAndFillChanges();
    testClipping();
    testXorAndRawPixel();
    return ege_test::finish("api.primitives");
}
