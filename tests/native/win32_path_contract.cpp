#include "test_support.h"

namespace {

void checkPathHits()
{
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

} // namespace

int main()
{
    checkPathHits();
    return ege_test::finish("Win32 path contract");
}
