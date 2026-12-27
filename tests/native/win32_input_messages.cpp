#include "../common/test_support.h"

namespace
{
using namespace ege;

bool sendToHiddenWindow(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    DWORD owner = 0;
    if (!EGE_CHECK(window == getHWnd() && GetWindowThreadProcessId(window, &owner) && owner == GetCurrentProcessId() &&
            !IsWindowVisible(window)))
    {
        return false;
    }
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(window, message, wParam, lParam, SMTO_ABORTIFHUNG | SMTO_BLOCK, 1000, &result)) {
        std::cerr << "Message " << message << " failed, Win32 error " << GetLastError() << '\n';
        return false;
    }
    return true;
}

void expectKey(int expected, key_msg_e kind, unsigned flags)
{
    // Only call the blocking reader after a nonempty keyboard queue is confirmed.
    if (!EGE_CHECK(kbmsg() != 0)) {
        return;
    }
    const key_msg key = getkey();
    EGE_CHECK_EQ(key.key, expected);
    EGE_CHECK_EQ(key.msg, kind);
    EGE_CHECK_EQ(key.flags, flags);
}

bool testKeyboard(HWND window)
{
    flushkey();
    EGE_CHECK_EQ(kbmsg(), 0);
    setunicodecharmessage(true);
    EGE_CHECK(getunicodecharmessage());
    if (!sendToHiddenWindow(window, WM_KEYDOWN, VK_CONTROL, 1) || !sendToHiddenWindow(window, WM_KEYDOWN, VK_SHIFT, 1))
    {
        return false;
    }
    EGE_CHECK(keystate(key_control) && keystate(key_shift));
    flushkey();
    EGE_CHECK_EQ(kbmsg(), 0);

    // Bit 30 indicates a previously pressed key. The low word contains the repeat count.
    if (!sendToHiddenWindow(window, WM_KEYDOWN, 'K', 1) || !sendToHiddenWindow(window, WM_KEYDOWN, 'K', 0x40000003)) {
        return false;
    }
    constexpr unsigned modifiers = key_flag_ctrl | key_flag_shift;
    expectKey('K', key_msg_down, modifiers | key_flag_first_down);
    expectKey('K', key_msg_down, modifiers);
    EGE_CHECK(keystate('K'));
    EGE_CHECK_EQ(keypress('K'), 1);
    EGE_CHECK_EQ(keypress('K'), 0);
    EGE_CHECK_EQ(keyrepeat('K'), 3);
    EGE_CHECK_EQ(keyrepeat('K'), 0);
    EGE_CHECK_EQ(keyrelease('K'), 0);
    constexpr LPARAM released = static_cast<LPARAM>(0xc0000001U);
    if (!sendToHiddenWindow(window, WM_KEYUP, 'K', released)) {
        return false;
    }
    expectKey('K', key_msg_up, modifiers);
    EGE_CHECK(!keystate('K'));
    EGE_CHECK_EQ(keyrelease('K'), 1);
    EGE_CHECK_EQ(keyrelease('K'), 0);
    if (!sendToHiddenWindow(window, WM_KEYUP, VK_SHIFT, released) ||
        !sendToHiddenWindow(window, WM_KEYUP, VK_CONTROL, released))
    {
        return false;
    }
    EGE_CHECK(!keystate(key_control) && !keystate(key_shift));
    flushkey();
    if (!sendToHiddenWindow(window, WM_KEYDOWN, 'A', 1) || !sendToHiddenWindow(window, WM_CHAR, 'a', 1) ||
        !sendToHiddenWindow(window, WM_KEYUP, 'A', released))
    {
        return false;
    }
    // Character peeks skip the printable key-down, leaving its translated character queued.
    EGE_CHECK(ege_kbhit() != 0);
    expectKey('a', key_msg_char, 0);
    expectKey('A', key_msg_up, 0);
    EGE_CHECK_EQ(kbmsg(), 0);

    constexpr unsigned glyph = 0x4e2d;
    if (!sendToHiddenWindow(window, WM_CHAR, glyph, 1)) {
        return false;
    }
    expectKey(glyph, key_msg_char, 0);
    setunicodecharmessage(false);
    setcodepage(CP_UTF8);
    if (!sendToHiddenWindow(window, WM_CHAR, glyph, 1)) {
        return false;
    }
    expectKey(0xe4, key_msg_char, 0);
    expectKey(0xb8, key_msg_char, 0);
    expectKey(0xad, key_msg_char, 0);
    EGE_CHECK_EQ(kbmsg(), 0);
    return true;
}

bool testRepeatLimit(HWND window)
{
    if (!sendToHiddenWindow(window, WM_KEYDOWN, 'R', 1)) {
        return false;
    }

    // The 16-bit counter saturates even when a single repeat batch crosses its limit.
    // The last two batches used to wrap to 0 and 1, losing the pending repeats.
    const struct
    {
        int delta;
        int expected;
    } cases[] = {{3, 65534}, {4, 65535}, {5, 65535}, {6, 65535}};

    for (const auto& sample : cases) {
        if (!sendToHiddenWindow(window, WM_KEYDOWN, 'R', 0x40000000 | 65531) ||
            !sendToHiddenWindow(window, WM_KEYDOWN, 'R', 0x40000000 | sample.delta))
        {
            return false;
        }
        if (!EGE_CHECK_EQ(keyrepeat('R'), sample.expected)) {
            std::cerr << "Repeat batches 65531 + " << sample.delta << '\n';
        }
        EGE_CHECK_EQ(keyrepeat('R'), 0);
    }
    if (!sendToHiddenWindow(window, WM_KEYUP, 'R', static_cast<LPARAM>(0xc0000001U))) {
        return false;
    }
    flushkey();
    return true;
}

bool testMouse(HWND window)
{
    flushmouse();
    EGE_CHECK_EQ(mousemsg(), 0);
    // Move and wheel messages exercise the mouse queue without taking capture.
    if (!sendToHiddenWindow(window, WM_MOUSEMOVE, MK_SHIFT, MAKELPARAM(-3, 19)) ||
        !sendToHiddenWindow(window, WM_MOUSEWHEEL, MAKEWPARAM(MK_CONTROL, -WHEEL_DELTA), MAKELPARAM(100, 200)))
    {
        return false;
    }
    if (EGE_CHECK(mousemsg() != 0)) {
        const auto move = getmouse();
        EGE_CHECK(move.is_move());
        EGE_CHECK_EQ(move.x, -3);
        EGE_CHECK_EQ(move.y, 19);
        EGE_CHECK_EQ(move.flags, unsigned(mouse_flag_shift));
    }
    if (EGE_CHECK(mousemsg() != 0)) {
        const auto wheel = getmouse();
        EGE_CHECK(wheel.is_wheel());
        EGE_CHECK_EQ(wheel.wheel, -WHEEL_DELTA);
        EGE_CHECK_EQ(wheel.flags, unsigned(mouse_flag_ctrl));
        // Wheel coordinates come from the last client move, regardless of desktop origin or DPI.
        EGE_CHECK_EQ(wheel.x, -3);
        EGE_CHECK_EQ(wheel.y, 19);
    }
    EGE_CHECK_EQ(mousemsg(), 0);
    if (!sendToHiddenWindow(window, WM_MOUSEMOVE, 0, MAKELPARAM(27, 31))) {
        return false;
    }
    EGE_CHECK(mousemsg() != 0);
    flushmouse();
    EGE_CHECK_EQ(mousemsg(), 0);
    int x = 0, y = 0;
    EGE_CHECK_EQ(mousepos(&x, &y), 0);
    EGE_CHECK_EQ(x, 27);
    EGE_CHECK_EQ(y, 31);
    return true;
}
} // namespace

int main()
{
    ege::initgraph(96, 64, ege::INIT_HIDE | ege::INIT_RENDERMANUAL | ege::INIT_NOFORCEEXIT);
    HWND window = ege::getHWnd();
    if (!window) {
        std::cerr << "Hidden test window unavailable\n";
        return 77;
    }
    EGE_CHECK(testKeyboard(window) && testRepeatLimit(window) && testMouse(window));
    ege::closegraph();
    return ege_test::finish("win32.input_messages");
}
