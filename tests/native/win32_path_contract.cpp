#include "test_support.h"

#include <cmath>

namespace {

void checkPathHits() {
    using namespace ege;
    ege_test::Image image(120, 100);
    PIMAGE target = image.value;
    EGE_CHECK(target != nullptr);
    if (!target) return;

    ege_path rect;
    ege_path_addrect(&rect, 0, 0, 20, 20);
    setbkcolor(BLACK, target);
    cleardevice(target);
    setviewport(20, 15, 120, 100, 1, target);
    ege_transform_translate(10, 5, target);
    setlinestyle(SOLID_LINE, 0, 4, target);
    setlinewidth(4, target);
    setlinecolor(RED, target);
    setfillcolor(GREEN, target);
    ege_fillpath(&rect, target);
    ege_drawpath(&rect, target);

    // Check the physical pixels independently of both hit tests and getpixel's viewport.
    const color_t* pixels = getbuffer(target);
    EGE_CHECK(pixels != nullptr);
    if (!pixels) return;
    EGE_CHECK((pixels[30 * 120 + 40] & 0xffffff) == (GREEN & 0xffffff));
    EGE_CHECK((pixels[30 * 120 + 30] & 0xffffff) == (RED & 0xffffff));
    EGE_CHECK(ege_path_inpath(&rect, 40, 30, target));
    EGE_CHECK(ege_path_instroke(&rect, 30, 30, target));
    EGE_CHECK(!ege_path_instroke(&rect, 40, 30, target));
    EGE_CHECK(!ege_path_inpath(&rect, 10, 10, target));
    EGE_CHECK(!ege_path_instroke(&rect, 0, 10, target));
    EGE_CHECK(ege_path_inpath(&rect, 10, 10));
    EGE_CHECK(ege_path_instroke(&rect, 0, 10));

    // Non-uniform scale followed by a quarter turn maps (x,y) to (90-3y,30+2x).
    setviewport(0, 0, 120, 100, 1, target);
    ege_transform_reset(target);
    ege_transform_translate(90, 30, target);
    ege_transform_rotate(90, target);
    ege_transform_scale(2, 3, target);
    EGE_CHECK(ege_path_inpath(&rect, 60, 50, target));
    EGE_CHECK(!ege_path_inpath(&rect, 20, 50, target));
    EGE_CHECK(ege_path_instroke(&rect, 30, 50, target));
    EGE_CHECK(!ege_path_instroke(&rect, 60, 50, target));
}

void checkViewportTransform() {
    using namespace ege;
    ege_test::Image image(120, 100);
    PIMAGE target = image.value;
    EGE_CHECK(target != nullptr);
    if (!target) return;

    setbkcolor(BLACK, target);
    cleardevice(target);
    setviewport(20, 15, 120, 100, 1, target);
    ege_transform_rotate(90, target);
    ege_transform_translate(80, -220, target);
    const ege_point p = ege_transform_calc(25, 27, target);
    EGE_CHECK(std::abs(p.x - 193) < 0.01f && std::abs(p.y - 105) < 0.01f);

    // A reset must leave the viewport in effect, including its clip.
    ege_path rect;
    ege_path_addrect(&rect, 0, 0, 20, 20);
    ege_transform_reset(target);
    setfillcolor(WHITE, target);
    ege_fillpath(&rect, target);
    const color_t* pixels = getbuffer(target);
    EGE_CHECK(pixels != nullptr);
    if (!pixels) return;
    int differences = 0;
    for (int y = 0; y < 100; ++y) {
        for (int x = 0; x < 120; ++x) {
            const bool inside = x >= 20 && x < 40 && y >= 15 && y < 35;
            const color_t expected = inside ? WHITE : BLACK;
            if ((pixels[y * 120 + x] ^ expected) & 0xffffff) ++differences;
        }
    }
    EGE_CHECK(differences == 0);

    const ege_transform_matrix world = { 2, 0, 0, 3, 10, 5 };
    ege_set_transform(&world, target);
    EGE_CHECK(ege_path_inpath(&rect, 60, 70, target));
    EGE_CHECK(!ege_path_inpath(&rect, 15, 10, target));
    setviewport(3, 7, 120, 100, 0, target);
    ege_transform_matrix saved{};
    ege_get_transform(&saved, target);
    EGE_CHECK(saved.m11 == 2 && saved.m22 == 3 && saved.m31 == 10 && saved.m32 == 5);
    ege_transform_reset(target);
    ege_set_transform(&saved, target);
    const ege_point restored = ege_transform_calc(ege_point{ 2, 3 }, target);
    EGE_CHECK(restored.x == 14 && restored.y == 14);
    EGE_CHECK(ege_path_inpath(&rect, 51, 69, target));
    EGE_CHECK(!ege_path_inpath(&rect, 11, 8, target));
}

} // namespace

int main() {
    checkPathHits();
    checkViewportTransform();
    return ege_test::finish("Win32 path contract");
}
