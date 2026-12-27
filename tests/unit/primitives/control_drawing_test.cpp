#include "test_support.h"
#include "ege/egecontrolbase.h"

#include <algorithm>
#include <vector>

namespace
{
using namespace ege;

constexpr color_t red   = EGERGB(255, 0, 0);
constexpr color_t green = EGERGB(0, 255, 0);
constexpr color_t blue  = EGERGB(0, 0, 255);
constexpr int     w = 24, h = 16;

class Panel final : public egeControlBase
{
public:
    explicit Panel(color_t color) : ink(color) { size(8, 6); }

    color_t          ink;
    int              hits = 0, localX = 0, localY = 0, lost = 0;
    std::vector<int> keys;

    void onDraw(PIMAGE image) const override
    {
        EGE_CHECK(image == gettarget());
        setbkcolor(ink, image);
        cleardevice(image);
    }

    int onMouse(int x, int y, int) override
    {
        EGE_CHECK(buf() == gettarget());
        ++hits;
        localX = x;
        localY = y;
        return 0;
    }

    int onKeyDown(int key, int) override
    {
        keys.push_back(key);
        return 0;
    }

    int onKeyUp(int key, int) override
    {
        keys.push_back(-key);
        return 0;
    }

    int onKeyChar(int key, int) override
    {
        keys.push_back(key);
        return 0;
    }

    void onLostFocus() override { ++lost; }
};

void testOrder(PIMAGE target)
{
    egeControlBase root;
    Panel          a(red), b(green);
    a.move(2, 3);
    b.move(6, 5);

    auto check = [&](const char* name, color_t top) {
        color_t expected[h][w];
        for (auto& row : expected) {
            std::fill_n(row, w, blue);
        }
        if (!ege_test::writePixels(target, expected)) {
            return;
        }
        root.draw(target);
        GdiFlush();
        EGE_CHECK(gettarget() == target);
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                const bool inA = x >= 2 && x < 10 && y >= 3 && y < 9;
                const bool inB = x >= 6 && x < 14 && y >= 5 && y < 11;
                if (inA && inB) {
                    expected[y][x] = top;
                } else if (inA) {
                    expected[y][x] = red;
                } else if (inB) {
                    expected[y][x] = green;
                }
            }
        }
        ege_test::checkPixels(name, target, expected, 0xffffffU);
        a.hits = b.hits = 0;
        root.mouse(7, 6, mouse_msg_move);
        EGE_CHECK_EQ(a.hits, int(top == red));
        EGE_CHECK_EQ(b.hits, int(top == green));
    };
    check("creation order", green);
    a.zorderup();
    check("raise", red);
    a.zorderdown();
    check("lower", green);
    EGE_CHECK_EQ(root.delchild(&a), 1);
    EGE_CHECK_EQ(root.delchild(&a), 0);
    root.addchild(&a);
    EGE_CHECK(b < a);
    check("new z-order after reattachment", red);
    b.zorderset(100);
    check("explicit z-order", green);
}

void testCapture(PIMAGE target)
{
    egeControlBase root;
    Panel          a(red), b(green);
    a.move(2, 3);
    b.move(12, 4);
    a.zorderup();
    a.capmouse(true);
    root.mouse(5, 6, mouse_msg_move);
    EGE_CHECK_EQ(a.hits, 1);
    EGE_CHECK_EQ(a.localX, 3);
    EGE_CHECK_EQ(a.localY, 3);
    root.mouse(13, 5, mouse_msg_move);
    EGE_CHECK_EQ(a.hits, 2);
    EGE_CHECK_EQ(a.localX, 11);
    EGE_CHECK_EQ(b.hits, 0);
    a.capmouse(false);
    root.mouse(13, 5, mouse_msg_down);
    EGE_CHECK_EQ(b.hits, 1);
    EGE_CHECK(b.iscapture());
    root.keymsgdown('A', 0);
    root.keymsgchar('a', 0);
    root.keymsgup('A', 0);
    EGE_CHECK(b.keys == std::vector<int>({'A', 'a', -'A'}));
    EGE_CHECK(a.keys.empty());
    root.mouse(5, 6, mouse_msg_down);
    EGE_CHECK_EQ(b.lost, 1);
    EGE_CHECK(!b.iscapture() && a.iscapture());
    for (int i = 0; i < 2; ++i) {
        a.visible(i == 1);
        a.enable(i == 0);
        root.keymsgdown('B', 0);
        root.keymsgchar('b', 0);
        root.keymsgup('B', 0);
        root.mouse(5, 6, mouse_msg_move);
    }
    EGE_CHECK(a.keys.empty());
    EGE_CHECK_EQ(a.hits, 3);
    EGE_CHECK(gettarget() == target);
}

void testCapturedClick()
{
    egeControlBase root;
    Panel          a(red), b(green);
    a.move(2, 3);
    b.move(12, 4);
    a.capmouse(true);
    root.mouse(13, 5, mouse_msg_down);
    EGE_CHECK_EQ(a.hits, 1);
    EGE_CHECK_EQ(b.hits, 0);
    EGE_CHECK(!a.iscapture() && !b.iscapture());
    root.mouse(5, 6, mouse_msg_down);
    EGE_CHECK_EQ(a.hits, 2);
    EGE_CHECK(a.iscapture());
    root.keymsgdown('K', 0);
    EGE_CHECK(a.keys == std::vector<int>{'K'});
    EGE_CHECK(b.keys.empty());
    a.capmouse(false);
}

void testMask(PIMAGE target)
{
    egeControlBase root;
    Panel          back(blue), front(red);
    front.blendmode(egeControlBase::ALPHABLEND);
    // A zero mask leaves the pixel and hit testing to the lower sibling.
    auto* mask = ege_test::checkedBuffer("control mask", front.filter(), 8, 6);
    if (!mask) {
        return;
    }
    std::fill_n(getbuffer(front.filter()), 8 * 6, 0U);
    putpixel(4, 2, 0xffU, front.filter());
    root.draw(target);
    GdiFlush();
    EGE_CHECK_EQ(getpixel(3, 2, target) & 0xffffffU, blue & 0xffffffU);
    EGE_CHECK_EQ(getpixel(4, 2, target) & 0xffffffU, red & 0xffffffU);
    root.mouse(3, 2, mouse_msg_move);
    root.mouse(4, 2, mouse_msg_move);
    EGE_CHECK_EQ(back.hits, 1);
    EGE_CHECK_EQ(front.hits, 1);
    EGE_CHECK_EQ(front.localX, 4);
    front.visible(false);
    root.draw(target);
    GdiFlush();
    EGE_CHECK_EQ(getpixel(4, 2, target) & 0xffffffU, blue & 0xffffffU);
}
} // namespace

int main()
{
    ege_test::Image target(w, h);
    if (ege_test::checkedBuffer("controls", target.value, w, h)) {
        ege::PIMAGE old = ege::gettarget();
        ege::settarget(target.value);
        testOrder(target.value);
        testCapture(target.value);
        testCapturedClick();
        testMask(target.value);
        ege::settarget(old);
    }
    return ege_test::finish("api.control_drawing");
}
