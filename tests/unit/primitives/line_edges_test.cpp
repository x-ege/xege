#include "drawing_checks.h"

#include <algorithm>

namespace
{
using namespace drawing;
using Pixels = color_t[side][side];

void clear(Pixels& pixels)
{
    for (auto& row : pixels) {
        std::fill_n(row, side, background);
    }
}

void testEdges(ege::PIMAGE image)
{
    Pixels expected;
    clear(expected);
    ege::setviewport(0, 0, 32, 24, 1, image);
    // Leave a guard area in the allocation so a write beyond the viewport is observable.
    ege::line_f(32, 4, 32, 18, image);
    ege::line_f(3, 24, 28, 24, image);
    ege::line_f(31.75f, 1, 31.75f, 19, image);
    ege::line_f(0, 23.75f, 31, 23.75f, image);
    ege::line_f(6, 6, 6, 6, image);
    ege_test::checkPixels("excluded edges and zero length", image, expected);

    // A shallow crossing and a steep crossing round onto the outside row/column.
    ege::line_f(0, 21, 24, 24, image);
    ege::line_f(29, 0, 32, 24, image);
    for (int i = 0; i < 20; ++i) {
        expected[21 + (i + 4) / 8][i] = ink;
        expected[i][29 + (i + 4) / 8] = ink;
    }
    ege_test::checkPixels("minor axis rounded at bottom and right", image, expected);

    ege::line_f(31, 23, 31, 0, image);
    ege::line_f(0, 23, 32, 23, image);
    for (int y = 1; y < 24; ++y) {
        expected[y][31] = ink;
    }
    std::fill_n(expected[23], 32, ink);
    ege_test::checkPixels("last visible row and reversed column", image, expected);
}

void testReversedClipping(ege::PIMAGE image)
{
    // A clipped or fractional start must not make the opposite endpoint inclusive.
    const struct
    {
        float x, y;
        int   endX, endY, dx, dy, count;
    } cases[] = {{40, 4, 17, 4, 1, 0, 14}, {4, 35, 4, 9, 0, 1, 14}, {35, 25, 18, 8, 1, 1, 13},
        {28.25f, 4, 17, 4, 1, 0, 11}, {4, 22.25f, 4, 9, 0, 1, 13}};

    for (const auto& line : cases) {
        Pixels expected;
        clear(expected);
        expected[line.endY][line.endX] = fill;
        if (!ege_test::writePixels(image, expected)) {
            return;
        }
        ege::line_f(line.x, line.y, float(line.endX), float(line.endY), image);
        for (int i = 1; i <= line.count; ++i) {
            expected[line.endY + i * line.dy][line.endX + i * line.dx] = ink;
        }
        ege_test::checkPixels("reverse clipping preserves endpoint", image, expected);
    }
}

void testPointContact(ege::PIMAGE image)
{
    Pixels expected;
    clear(expected);
    if (!ege_test::writePixels(image, expected)) {
        return;
    }
    ege::setviewport(8, 6, 40, 30, 1, image);
    ege::line_f(2, 9, 8, 9, image);
    ege::line_f(10, 1, 10, 6, image);
    ege::line_f(5, 3, 8, 6, image);
    ege_test::checkPixels("only endpoint touches clip", image, expected);
    ege::line_f(8, 9, 2, 9, image);
    ege::line_f(10, 6, 10, 1, image);
    ege::line_f(8, 6, 5, 3, image);
    expected[9][8] = expected[6][10] = expected[6][8] = ink;
    ege_test::checkPixels("only start touches clip", image, expected);
}

void testHalfPixels(ege::PIMAGE image)
{
    ege::setviewport(0, 0, side, side, 1, image);
    for (bool reverse : {false, true}) {
        ege::cleardevice(image);
        if (reverse) {
            ege::line_f(6, 0, 0, 1, image);
            ege::line_f(0, 6, 1, 0, image);
        } else {
            ege::line_f(0, 1, 6, 0, image);
            ege::line_f(1, 0, 0, 6, image);
        }
        sample("shallow midpoint", image, 3, 1, ink);
        sample("steep midpoint", image, 1, 3, ink);
        sample("shallow guard", image, 3, 0, background);
        sample("steep guard", image, 0, 3, background);
    }
}

void testPhysicalCoordinates(ege::PIMAGE image)
{
    Pixels expected;
    clear(expected);
    if (!ege_test::writePixels(image, expected)) {
        return;
    }
    ege::setviewport(8, 6, 80, 72, 1, image);
    // Unlike GDI line(), the _f functions take physical coordinates.
    ege::line_f(2, 9, 28, 9, image);
    ege::line_f(10, 2, 10, 30, image);
    std::fill(expected[9] + 8, expected[9] + 28, ink);
    for (int y = 6; y < 30; ++y) {
        expected[y][10] = ink;
    }
    ege::line_f(6, 60, 64, 60, image);
    std::fill(expected[60] + 8, expected[60] + side, ink);
    ege_test::checkPixels("viewport intersected with backing store", image, expected);

    ege::line_f(12.0625f, 14, 22.25f, 14, image);
    ege::line_f(25, 13.0625f, 25, 24.25f, image);
    std::fill(expected[14] + 13, expected[14] + 23, ink);
    for (int y = 14; y <= 24; ++y) {
        expected[y][25] = ink;
    }
    ege_test::checkPixels("fractional starts and ends", image, expected);
}

void testHiddenLine(ege::PIMAGE image)
{
    ege::setviewport(0, 0, side, side, 1, image);
    ege::cleardevice(image);
    ege::setlinestyle(ege::NULL_LINE, 0, 1, image);
    ege::line_f(4, 3, 16, 3, image);
    ege::moveto(8, 5, image);
    ege::lineto_f(19, 21, image);
    ege::linerel_f(-5, 7, image);
    EGE_CHECK_EQ(ege::getx(image), 14);
    EGE_CHECK_EQ(ege::gety(image), 28);
    guard("NULL_LINE must only advance the cursor", image);
    ege::setlinestyle(ege::SOLID_LINE, 0, 1, image);
    ege::linerel_f(3, 0, image);
    sample("visible stroke starts at new cursor", image, 14, 28, ink);
    sample("end excluded", image, 17, 28, background);
}
} // namespace

int main()
{
    ege_test::Image canvas(side, side);
    if (prepare(canvas.value)) {
        testEdges(canvas.value);
        testReversedClipping(canvas.value);
        testPointContact(canvas.value);
        testHalfPixels(canvas.value);
        testPhysicalCoordinates(canvas.value);
        testHiddenLine(canvas.value);
    }
    return ege_test::finish("api.line_edges");
}
