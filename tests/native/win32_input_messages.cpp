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

bool testCharacterReaders(HWND window)
{
    setunicodecharmessage(true);
    flushkey();
    constexpr LPARAM released = static_cast<LPARAM>(0xc0000001U);

    const struct
    {
        int vk, character;
    } translated[] = {{VK_BACK, '\b'}, {VK_TAB, '\t'}, {VK_RETURN, '\r'}, {VK_ESCAPE, 27}, {VK_SPACE, ' '},
        {VK_OEM_1, ';'}, {'9', '9'}};

    for (const auto& key : translated) {
        if (!sendToHiddenWindow(window, WM_KEYDOWN, key.vk, 1) ||
            !sendToHiddenWindow(window, WM_CHAR, key.character, 1) ||
            !sendToHiddenWindow(window, WM_KEYUP, key.vk, released))
        {
            return false;
        }
        if (!EGE_CHECK(ege::kbhit() != 0) || !EGE_CHECK(ege_kbhit() != 0)) {
            return false;
        }
        EGE_CHECK_EQ(ege::getch(), key.character);
        EGE_CHECK_EQ(ege_kbhit(), 0);
        EGE_CHECK_EQ(kbmsg(), 0);
    }

    for (int vk : {VK_LEFT, VK_DELETE, VK_F1, VK_F12}) {
        if (!sendToHiddenWindow(window, WM_KEYDOWN, vk, 1) || !EGE_CHECK(ege_kbhit() != 0)) {
            return false;
        }
        EGE_CHECK_EQ(ege_getch(), 0x100 | vk);
        if (!sendToHiddenWindow(window, WM_KEYUP, vk, released)) {
            return false;
        }
        EGE_CHECK_EQ(ege_kbhit(), 0);
    }

    // The deprecated Ex APIs expose the message type and first-down bit.
    if (!sendToHiddenWindow(window, WM_SYSKEYDOWN, VK_F6, 1) ||
        !sendToHiddenWindow(window, WM_SYSKEYUP, VK_F6, released))
    {
        return false;
    }
    if (!EGE_CHECK(kbhitEx(KEYMSG_DOWN_FLAG) != 0)) {
        return false;
    }
    EGE_CHECK_EQ(getchEx(KEYMSG_DOWN_FLAG), KEYMSG_DOWN | KEYMSG_FIRSTDOWN | VK_F6);
    if (!EGE_CHECK(kbhitEx(KEYMSG_UP_FLAG) != 0)) {
        return false;
    }
    EGE_CHECK_EQ(getchEx(KEYMSG_UP_FLAG), KEYMSG_UP | VK_F6);
    if (!sendToHiddenWindow(window, WM_KEYDOWN, 'Z', 1) || !sendToHiddenWindow(window, WM_CHAR, 'z', 1) ||
        !sendToHiddenWindow(window, WM_KEYUP, 'Z', released) || !EGE_CHECK(kbhitEx(KEYMSG_CHAR_FLAG) != 0))
    {
        return false;
    }
    EGE_CHECK_EQ(getchEx(KEYMSG_CHAR_FLAG), KEYMSG_CHAR | 'z');
    EGE_CHECK_EQ(kbhitEx(KEYMSG_CHAR_FLAG), 0);
    EGE_CHECK_EQ(kbmsg(), 0);
    for (int invalid : {-1, 0, 65536}) {
        EGE_CHECK(!keystate(invalid));
        EGE_CHECK_EQ(keypress(invalid), 0);
        EGE_CHECK_EQ(keyrelease(invalid), 0);
        EGE_CHECK_EQ(keyrepeat(invalid), 0);
    }
    return true;
}

bool testLegacyMouse(HWND window)
{
    flushmouse();
    const WPARAM buttons = MK_LBUTTON | MK_MBUTTON | MK_XBUTTON1 | MK_SHIFT;
    const WPARAM wheel   = MAKEWPARAM(MK_RBUTTON | MK_XBUTTON2 | MK_CONTROL, 2 * WHEEL_DELTA);
    if (!sendToHiddenWindow(window, WM_MOUSEMOVE, buttons, MAKELPARAM(-29, -9)) ||
        !sendToHiddenWindow(window, WM_MOUSEWHEEL, wheel, MAKELPARAM(300, 200)) || !EGE_CHECK(mousemsg() != 0))
    {
        return false;
    }
    const auto move = GetMouseMsg();
    EGE_CHECK_EQ(move.uMsg, UINT(WM_MOUSEMOVE));
    EGE_CHECK(move.mkLButton && move.mkMButton && move.mkXButton1 && move.mkShift);
    EGE_CHECK(!move.mkRButton && !move.mkXButton2 && !move.mkCtrl);
    EGE_CHECK_EQ(move.x, -29);
    EGE_CHECK_EQ(move.y, -9);
    EGE_CHECK_EQ(move.wheel, 0);
    if (!EGE_CHECK(mousemsg() != 0)) {
        return false;
    }
    const auto scroll = GetMouseMsg();
    EGE_CHECK_EQ(scroll.uMsg, UINT(WM_MOUSEWHEEL));
    EGE_CHECK(!scroll.mkLButton && !scroll.mkMButton && !scroll.mkXButton1 && !scroll.mkShift);
    EGE_CHECK(scroll.mkRButton && scroll.mkXButton2 && scroll.mkCtrl);
    EGE_CHECK_EQ(scroll.x, -29);
    EGE_CHECK_EQ(scroll.y, -9);
    EGE_CHECK_EQ(scroll.wheel, 2 * WHEEL_DELTA);
    EGE_CHECK_EQ(mousemsg(), 0);
    return true;
}

bool testKeyEncoding(HWND window)
{
    constexpr WPARAM high = 0xd83d, low = 0xde00; // UTF-16 encoding of U+1F600
    constexpr LPARAM released = static_cast<LPARAM>(0xc0000001U);
    setcodepage(CP_UTF8);

    for (bool unicode : {true, false}) {
        flushkey();
        setunicodecharmessage(unicode);
        // A virtual key above ASCII must stay a single key even in UTF-8 character mode.
        if (!sendToHiddenWindow(window, WM_KEYDOWN, VK_OEM_1, 1)) {
            return false;
        }
        expectKey(VK_OEM_1, key_msg_down, key_flag_first_down);
        EGE_CHECK_EQ(kbmsg(), 0);
        EGE_CHECK(keystate(VK_OEM_1));
        EGE_CHECK(!keystate(0xc2)); // Would be the lead byte of a mistakenly converted 0xba.
        if (!sendToHiddenWindow(window, WM_KEYUP, VK_OEM_1, released)) {
            return false;
        }
        expectKey(VK_OEM_1, key_msg_up, 0);
        EGE_CHECK(!keystate(VK_OEM_1));
        EGE_CHECK_EQ(kbmsg(), 0);
        flushkey();

        if (!sendToHiddenWindow(window, WM_CHAR, high, 1)) {
            return false;
        }
        if (unicode) {
            expectKey(high, key_msg_char, 0);
        }
        EGE_CHECK_EQ(kbmsg(), 0);
        if (!sendToHiddenWindow(window, WM_CHAR, low, 1) || !sendToHiddenWindow(window, WM_CHAR, 0x4e2d, 1)) {
            return false;
        }
        if (unicode) {
            expectKey(low, key_msg_char, 0);
            expectKey(0x4e2d, key_msg_char, 0);
        } else {
            for (int byte : {0xf0, 0x9f, 0x98, 0x80, 0xe4, 0xb8, 0xad}) {
                expectKey(byte, key_msg_char, 0);
            }
        }
        EGE_CHECK_EQ(kbmsg(), 0);
    }

    // A keyboard message between the two units must not consume a pending high surrogate.
    if (!sendToHiddenWindow(window, WM_CHAR, high, 1) || !sendToHiddenWindow(window, WM_KEYDOWN, VK_F5, 1) ||
        !sendToHiddenWindow(window, WM_KEYUP, VK_F5, released) || !sendToHiddenWindow(window, WM_CHAR, low, 1))
    {
        return false;
    }
    expectKey(VK_F5, key_msg_down, key_flag_first_down);
    expectKey(VK_F5, key_msg_up, 0);
    for (int byte : {0xf0, 0x9f, 0x98, 0x80}) {
        expectKey(byte, key_msg_char, 0);
    }
    EGE_CHECK_EQ(kbmsg(), 0);

    // Neither a mode switch nor a code-page switch may splice unrelated UTF-16 units.
    for (bool changePage : {false, true}) {
        if (!sendToHiddenWindow(window, WM_CHAR, high, 1)) {
            return false;
        }
        if (changePage) {
            setcodepage(CP_ACP);
            setcodepage(CP_UTF8);
        } else {
            setunicodecharmessage(true);
            setunicodecharmessage(false);
        }
        if (!sendToHiddenWindow(window, WM_CHAR, low, 1)) {
            return false;
        }
        // Permit either rejection or a replacement character for a lone low surrogate.
        if (kbmsg()) {
            EGE_CHECK(getkey().key != 0xf0);
            flushkey();
        }
    }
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
    EGE_CHECK(testKeyboard(window) && testRepeatLimit(window) && testCharacterReaders(window) &&
        testKeyEncoding(window) && testMouse(window) && testLegacyMouse(window));
    ege::closegraph();
    return ege_test::finish("win32.input_messages");
}
