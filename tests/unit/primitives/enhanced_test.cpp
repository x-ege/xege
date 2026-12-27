#include "drawing_checks.h"

#include <cstring>

namespace
{
using namespace drawing;
const ege::ege_point box[]  = {{16, 16}, {48, 16}, {48, 48}, {16, 48}, {16, 16}};
const ege::ege_point arch[] = {{8, 48}, {8, 16}, {56, 16}, {56, 48}};

void testContours(ege::PIMAGE image)
{
    // Open and closed contours share three edges. Only a closed one has a left edge.
    auto contour = [&](const char* name, auto draw, bool closed, bool curved) {
        ege::cleardevice(image);
        draw();
        sample(name, image, 32, curved ? 12 : 16, ink, 1);
        sample(name, image, 48, 48, ink, 1);
        sample(name, image, curved ? 12 : 16, 32, closed ? ink : background, closed ? 1 : 0);
        sample(name, image, 32, 32, background);
        guard(name, image, 10, 10, 55, 55);
    };
    contour("polyline", [&] { ege::ege_polyline(4, box, image); }, false, false);
    contour("polygon", [&] { ege::ege_polygon(4, box, image); }, true, false);
    contour("drawpoly open", [&] { ege::ege_drawpoly(4, box, image); }, false, false);
    contour("drawpoly closed", [&] { ege::ege_drawpoly(5, box, image); }, true, false);
    contour("rectangle", [&] { ege::ege_rectangle(16, 16, 32, 32, image); }, true, false);
    contour("curve zero tension", [&] { ege::ege_drawcurve(4, box, 0.0f, image); }, false, false);
    contour("closed curve zero tension", [&] { ege::ege_drawclosedcurve(4, box, 0.0f, image); }, true, false);
    contour("closed curve", [&] { ege::ege_drawclosedcurve(4, box, image); }, true, true);

    ege::cleardevice(image);
    ege::ege_drawcurve(4, box, image);
    sample("curve bows above top segment", image, 32, 14, ink, 1);
    sample("curve remains open", image, 16, 32, background);
    guard("curve", image, 10, 10, 55, 55);
    for (int variant = 0; variant < 3; ++variant) {
        ege::cleardevice(image);
        if (variant == 0) {
            ege::ege_fillpoly(4, box, image);
        } else if (variant == 1) {
            ege::ege_fillclosedcurve(4, box, 0.0f, image);
        } else {
            ege::ege_fillclosedcurve(4, box, image);
        }
        sample("contour interior", image, 32, 32, fill);
        sample("tension changes fill", image, 32, 14, variant == 2 ? fill : background);
        guard("filled contour", image, 10, 10, 55, 55);
    }

    // At t=1/2 the cubic weights are 1:3:3:1. The curve misses both control points.
    for (auto draw : {ege::ege_bezier, ege::ege_drawbezier}) {
        ege::cleardevice(image);
        draw(4, arch, image);
        sample("cubic midpoint", image, 32, 24, ink, 1);
        sample("control point", image, 8, 16, background);
        sample("chord", image, 32, 48, background);
        guard("cubic", image, 6, 22, 59, 51);
    }
}

void testBezierSegments(ege::PIMAGE image)
{
    // Two cubics share (32,32). Extra control points alone cannot form a third segment.
    const ege::ege_point chain[] = {{8, 32}, {8, 8}, {32, 8}, {32, 32}, {32, 56}, {56, 56}, {56, 32}, {60, 4}, {4, 60}};
    color_t              expected[side][side];
    ege::cleardevice(image);
    ege::ege_drawbezier(4, nullptr, image);
    ege::ege_bezier(3, chain, image);
    guard("incomplete first cubic", image);
    ege::ege_bezier(7, chain, image);
    sample("first cubic midpoint", image, 20, 14, ink, 1);
    sample("second cubic midpoint", image, 44, 50, ink, 1);
    sample("shared endpoint", image, 32, 32, ink, 1);
    guard("cubic chain", image, 6, 12, 59, 53);
    std::memcpy(expected, ege::getbuffer(image), sizeof(expected));
    for (int n : {8, 9}) {
        ege::cleardevice(image);
        ege::ege_drawbezier(n, chain, image);
        ege_test::checkPixels("ege_drawbezier ignores incomplete tail", image, expected, rgb);
    }
}

void testCornerLimits(ege::PIMAGE image)
{
    // Uniform corners stop growing at half the shorter side. Equal sides leave no straight edges.
    const struct
    {
        int width, height, radius;
    } cases[] = {{40, 40, 20}, {40, 24, 12}, {24, 40, 12}};

    color_t expected[side][side];
    for (const auto& shape : cases) {
        for (bool filled : {false, true}) {
            auto draw = [&](int radius) {
                ege::cleardevice(image);
                if (filled) {
                    ege::ege_fillroundrect(12, 12, shape.width, shape.height, radius, image);
                } else {
                    ege::ege_roundrect(12, 12, shape.width, shape.height, radius, image);
                }
            };
            draw(shape.radius);
            sample("capped corner", image, 14, 14, background);
            sample("capped top", image, 12 + shape.width / 2, filled ? 14 : 12, filled ? fill : ink, 1);
            sample("capped center", image, 12 + shape.width / 2, 12 + shape.height / 2, filled ? fill : background);
            std::memcpy(expected, ege::getbuffer(image), sizeof(expected));
            draw(32);
            ege_test::checkPixels(
                filled ? "filled uniform radius limit" : "outline uniform radius limit", image, expected, rgb);
        }
    }

    // Separate radii use clockwise priority instead. Here 32,32,32,32 becomes 32,8,32,8.
    ege::cleardevice(image);
    ege::ege_fillroundrect(12, 12, 40, 40, 32, 32, 32, 32, image);
    sample("top left has priority", image, 16, 16, background);
    sample("top right reduced", image, 48, 16, fill);
    sample("bottom right has priority", image, 48, 48, background);
    sample("bottom left reduced", image, 16, 48, fill);
    guard("corner priority", image, 12, 12, 52, 52);
}

void testRoundShapes(ege::PIMAGE image)
{
    for (bool filled : {false, true}) {
        for (bool circle : {false, true}) {
            ege::cleardevice(image);
            if (circle) {
                (filled ? ege::ege_fillcircle : ege::ege_circle)(32, 32, 16, image);
            } else {
                (filled ? ege::ege_fillellipse : ege::ege_ellipse)(12, 20, 40, 24, image);
            }
            const int     rx = circle ? 16 : 20, ry = circle ? 16 : 12;
            const int     inset = filled ? 2 : 0;
            const color_t edge  = filled ? fill : ink;
            for (int sign : {-1, 1}) {
                sample("horizontal radius", image, 32 + sign * (rx - inset), 32, edge, 1);
                sample("vertical radius", image, 32, 32 + sign * (ry - inset), edge, 1);
            }
            sample("center", image, 32, 32, filled ? fill : background);
            sample("outside ellipse", image, 32 - rx + 2, 32 - ry + 2, background);
            guard("ellipse", image, 31 - rx, 31 - ry, 34 + rx, 34 + ry);
        }

        for (bool uniform : {false, true}) {
            ege::cleardevice(image);
            if (uniform) {
                if (filled) {
                    ege::ege_fillroundrect(12, 12, 40, 40, 12, image);
                } else {
                    ege::ege_roundrect(12, 12, 40, 40, 12, image);
                }
            } else {
                if (filled) {
                    ege::ege_fillroundrect(12, 12, 40, 40, 0, 12, 0, 12, image);
                } else {
                    ege::ege_roundrect(12, 12, 40, 40, 0, 12, 0, 12, image);
                }
            }
            sample("rounded top", image, 32, filled ? 14 : 12, filled ? fill : ink, 1);
            sample("rounded interior", image, 32, 32, filled ? fill : background);
            sample("rounded top right", image, 50, 14, background);
            sample("rounded bottom left", image, 14, 50, background);
            const int     offset = filled ? 2 : 0;
            const color_t corner = uniform ? background : (filled ? fill : ink);
            sample("top left radius", image, 12 + offset, 12 + offset, corner, (!uniform && !filled) ? 1 : 0);
            sample("bottom right radius", image, 52 - offset, 52 - offset, corner, (!uniform && !filled) ? 1 : 0);
            guard("roundrect", image, 11, 11, 54, 54);
        }
    }
    ege::cleardevice(image);
    ege::ege_fillroundrect(12, 12, 0, 40, 12, image);
    ege::ege_roundrect(12, 12, 40, 0, 12, image);
    guard("empty roundrect", image);

    // Positive sweep travels clockwise on screen. An arc has no radial segment.
    for (int sign : {-1, 1}) {
        for (int shape = 0; shape < 3; ++shape) {
            ege::cleardevice(image);
            auto draw = shape == 0 ? ege::ege_arc : shape == 1 ? ege::ege_pie : ege::ege_fillpie;
            draw(12, 12, 40, 40, 0, 90.0f * sign, image);
            if (shape < 2) {
                sample("circular edge", image, 46, 32 + 14 * sign, ink, 1);
                sample("radial line", image, 42, 32, shape == 1 ? ink : background, shape == 1 ? 1 : 0);
            }
            sample("sector interior", image, 40, 32 + 8 * sign, shape == 2 ? fill : background);
            sample("opposite sweep", image, 40, 32 - 8 * sign, background);
            guard("quarter sector", image, 30, sign > 0 ? 30 : 10, 55, sign > 0 ? 55 : 35);
        }
    }
}

void testPen(ege::PIMAGE image)
{
    ege::setcolor(ink, image);
    EGE_CHECK_EQ(ege::getcolor(image), ink);
    EGE_CHECK_EQ(ege::gettextcolor(image), ink);
    for (unsigned short pattern : {0x0f0f, 0xf0f0}) {
        ege::cleardevice(image);
        ege::setlinestyle(ege::USERBIT_LINE, pattern, 1, image);
        int            style = -1, width = -1;
        unsigned short bits = 0;
        ege::getlinestyle(&style, &bits, &width, image);
        EGE_CHECK_EQ(style, ege::USERBIT_LINE);
        EGE_CHECK_EQ(bits, pattern);
        EGE_CHECK_EQ(width, 1);
        ege::line(8, 24, 56, 24, image);
        const auto* pixels = ege_test::checkedBuffer("dashes", image, side, side);
        if (!pixels) {
            return;
        }
        int painted = 0;
        for (int x = 8; x < 56; ++x) {
            painted += (pixels[24 * side + x] & rgb) == (ink & rgb);
        }
        EGE_CHECK_EQ(painted, 24);
        guard("user dashes", image, 8, 24, 56, 25);
    }
    ege::cleardevice(image);
    ege::setlinestyle(ege::SOLID_LINE, 0, 8, image);
    ege::setlinecap(ege::LINECAP_FLAT, ege::LINECAP_SQUARE, image);
    ege::line_cap_type start = ege::LINECAP_ROUND, end = ege::LINECAP_ROUND;
    ege::getlinecap(&start, &end, image);
    EGE_CHECK_EQ(start, ege::LINECAP_FLAT);
    EGE_CHECK_EQ(end, ege::LINECAP_SQUARE);
    EGE_CHECK_EQ(ege::getlinecap(image), start);
    // Query single attributes of the current target without requesting the other fields.
    auto previous = ege::gettarget();
    EGE_CHECK_EQ(ege::settarget(image), ege::grOk);
    int style = -1, thickness = -1;
    ege::getlinestyle(&style);
    ege::getlinestyle(nullptr, nullptr, &thickness);
    EGE_CHECK_EQ(style, ege::SOLID_LINE);
    EGE_CHECK_EQ(thickness, 8);
    start = end = ege::LINECAP_ROUND;
    ege::getlinecap(&start, nullptr);
    ege::getlinecap(nullptr, &end);
    EGE_CHECK_EQ(start, ege::LINECAP_FLAT);
    EGE_CHECK_EQ(end, ege::LINECAP_SQUARE);
    ege::ege_line(16, 24, 48, 24);
    EGE_CHECK_EQ(ege::settarget(previous), ege::grOk);
    sample("flat start", image, 14, 24, background);
    sample("square end", image, 50, 24, ink);
    ege::setlinecap(ege::LINECAP_ROUND, image);
    ege::ege_line(16, 40, 48, 40, image);
    sample("round start", image, 14, 40, ink);
    sample("round corner", image, 12, 36, background);
    guard("cap bounds", image, 11, 19, 54, 46);

    ege::setlinejoin(ege::LINEJOIN_BEVEL, 6.0f, image);
    EGE_CHECK_EQ(ege::getlinejoin(image), ege::LINEJOIN_BEVEL);
    ege::setlinejoin(ege::LINEJOIN_ROUND, image);
    ege::line_join_type join  = ege::LINEJOIN_BEVEL;
    float               limit = 0;
    ege::getlinejoin(&join, &limit, image);
    EGE_CHECK_EQ(join, ege::LINEJOIN_ROUND);
    EGE_CHECK_EQ(limit, 6.0f);
    ege::setlinejoin(ege::LINEJOIN_MITER, 0.5f, image);
    ege::getlinejoin(nullptr, &limit, image);
    EGE_CHECK_EQ(limit, 1.0f);
    ege::getlinejoin(&join, nullptr, image);
    EGE_CHECK_EQ(join, ege::LINEJOIN_MITER);

    ege::cleardevice(image);
    ege::setlinestyle(ege::NULL_LINE, 0, 1, image);
    ege::ege_line(8, 8, 48, 48, image);
    ege::ege_polyline(4, box, image);
    ege::ege_polygon(4, box, image);
    ege::ege_drawcurve(4, box, image);
    ege::ege_drawcurve(4, box, 1.0f, image);
    ege::ege_drawclosedcurve(4, box, image);
    ege::ege_drawclosedcurve(4, box, 1.0f, image);
    ege::ege_drawbezier(4, arch, image);
    ege::ege_rectangle(8, 8, 40, 40, image);
    ege::ege_roundrect(12, 12, 40, 40, 12, image);
    ege::ege_ellipse(8, 8, 40, 40, image);
    ege::ege_arc(8, 8, 40, 40, 0, 90, image);
    ege::ege_pie(8, 8, 40, 40, 0, 90, image);
    guard("NULL_LINE", image);

    ege::cleardevice(image);
    ege::ege_fillroundrect(12, 12, 40, 40, 12, image);
    sample("NULL_LINE keeps roundrect fill", image, 32, 32, fill);
    guard("NULL_LINE keeps fill in bounds", image, 12, 12, 52, 52);
}

} // namespace

int main()
{
    ege_test::Image canvas(side, side);
    if (prepare(canvas.value)) {
        testContours(canvas.value);
        testBezierSegments(canvas.value);
        testCornerLimits(canvas.value);
        testRoundShapes(canvas.value);
        testPen(canvas.value);
    }
    return ege_test::finish("api.enhanced");
}
