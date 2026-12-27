#include "drawing_checks.h"

namespace
{
using namespace drawing;

bool insideSquare(int x, int y)
{
    return x >= 8 && x < 56 && y >= 8 && y < 56;
}

color_t expectedPixel(int x, int y)
{
    return insideSquare(x, y) ? ink : background;
}
} // namespace

int main()
{
    ege_test::Image canvas(side, side);
    if (prepare(canvas.value)) {
        // A convex perimeter-ordered polygon should cover the entire square.
        // This is deliberately separate from the tutorial's triangle-strip order.
        const ege::ege_colpoint perimeter[] = {{8, 8, ink}, {56, 8, ink}, {56, 56, ink}, {8, 56, ink}};
        ege::fillpoly_gradient(4, perimeter, canvas.value);
        ege_test::saveComparison("gradient_square", canvas.value, side, side, expectedPixel);
        const auto* pixels = ege_test::checkedBuffer("perimeter gradient square", canvas.value, side, side);
        if (pixels) {
            int     painted = 0, missing = 0, wrongColor = 0, outside = 0;
            color_t expected[side][side];
            for (int y = 0; y < side; ++y) {
                for (int x = 0; x < side; ++x) {
                    expected[y][x]       = expectedPixel(x, y);
                    const color_t actual = pixels[y * side + x] & rgb;
                    if (!insideSquare(x, y)) {
                        outside += actual != (background & rgb);
                    } else if (actual == (ink & rgb)) {
                        ++painted;
                    } else if (actual == (background & rgb)) {
                        ++missing;
                    } else {
                        ++wrongColor;
                    }
                }
            }
            std::cout << "fillpoly_gradient(4) perimeter order: (8,8) (56,8) (56,56) (8,56)\n"
                      << "64x64 RGB expected=2304 painted=" << painted << " missing=" << missing
                      << " wrong_color=" << wrongColor << " outside=" << outside << '\n';
            ege_test::checkPixels("perimeter gradient square must be complete", canvas.value, expected, rgb);
            guard("perimeter gradient square", canvas.value, 8, 8, 56, 56);
            EGE_CHECK_EQ(painted, 48 * 48);
            EGE_CHECK_EQ(missing, 0);
            EGE_CHECK_EQ(wrongColor, 0);
            EGE_CHECK_EQ(outside, 0);
        }
    }
    return ege_test::finish("api.gradient_square");
}
