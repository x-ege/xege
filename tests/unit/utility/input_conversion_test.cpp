#include "test_support.h"
#include "mouse.h"

namespace
{
using namespace ege;

void testButtonMessages()
{
    // Convert button messages directly. Delivering clicks to a HWND would take mouse capture.
    const struct
    {
        UINT     down, up, twice;
        WORD     xButton;
        unsigned flag;
        int      key;
    } buttons[] = {{WM_LBUTTONDOWN, WM_LBUTTONUP, WM_LBUTTONDBLCLK, 0, mouse_flag_left, key_mouse_l},
        {WM_RBUTTONDOWN, WM_RBUTTONUP, WM_RBUTTONDBLCLK, 0, mouse_flag_right, key_mouse_r},
        {WM_MBUTTONDOWN, WM_MBUTTONUP, WM_MBUTTONDBLCLK, 0, mouse_flag_mid, key_mouse_m},
        {WM_XBUTTONDOWN, WM_XBUTTONUP, WM_XBUTTONDBLCLK, XBUTTON1, mouse_flag_x1, key_mouse_x1},
        {WM_XBUTTONDOWN, WM_XBUTTONUP, WM_XBUTTONDBLCLK, XBUTTON2, mouse_flag_x2, key_mouse_x2}};

    for (const auto& button : buttons) {
        for (const UINT type : {button.down, button.up, button.twice}) {
            int        key = -1;
            const auto msg = mouseMessageConvert(
                type, MAKEWPARAM(MK_SHIFT | MK_CONTROL, button.xButton), MAKELPARAM(-32768, 32767), &key);
            EGE_CHECK_EQ(key, button.key);
            EGE_CHECK_EQ(msg.x, -32768);
            EGE_CHECK_EQ(msg.y, 32767);
            EGE_CHECK_EQ(msg.wheel, 0);
            EGE_CHECK_EQ(msg.is_up(), type == button.up);
            EGE_CHECK_EQ(msg.is_down(), type != button.up);
            EGE_CHECK_EQ(msg.is_doubleclick(), type == button.twice);
            unsigned expected = button.flag | mouse_flag_ctrl | mouse_flag_shift;
            if (type == button.twice) {
                expected |= mouse_flag_doubleclick;
            }
            EGE_CHECK_EQ(msg.flags, expected);
        }
    }
}

void testMoveAndWheel()
{
    int        key  = -1;
    const auto move = mouseMessageConvert(WM_MOUSEMOVE, MK_LBUTTON | MK_CONTROL, MAKELPARAM(11, -7), &key);
    EGE_CHECK_EQ(key, 0);
    EGE_CHECK(move.is_move() && !move.is_down() && !move.is_up());
    EGE_CHECK_EQ(move.flags, unsigned(mouse_flag_ctrl));
    for (int delta : {-240, -30, 30, 240}) {
        const auto wheel = mouseMessageConvert(WM_MOUSEWHEEL, MAKEWPARAM(MK_SHIFT, delta), MAKELPARAM(11, -7));
        EGE_CHECK(wheel.is_wheel() && !wheel.is_doubleclick());
        EGE_CHECK_EQ(wheel.flags, unsigned(mouse_flag_shift));
        EGE_CHECK_EQ(wheel.x, 11);
        EGE_CHECK_EQ(wheel.y, -7);
        EGE_CHECK_EQ(wheel.wheel, delta);
    }
}
} // namespace

int main()
{
    testButtonMessages();
    testMoveAndWheel();
    return ege_test::finish("internal.input_conversion");
}
