#include <graphics.h>
#include <windows.h>

#include <cstdio>
#include <initializer_list>

namespace
{
bool check(bool ok, const char* expression, int line)
{
    if (!ok) {
        std::fprintf(stderr, "win32.console line %d failed: %s\n", line, expression);
    }
    return ok;
}

#define REQUIRE(expression)                                \
    do {                                                   \
        if (!check((expression), #expression, __LINE__)) { \
            return false;                                  \
        }                                                  \
    } while (false)

bool closed()
{
    REQUIRE(!ege::clear_console());
    REQUIRE(!ege::hide_console());
    REQUIRE(!ege::show_console());
    REQUIRE(!ege::close_console());
    return true;
}

bool checkBuffer(HANDLE output)
{
    CONSOLE_SCREEN_BUFFER_INFO before{};
    REQUIRE(GetConsoleScreenBufferInfo(output, &before));
    REQUIRE(before.dwSize.X > 2 && before.dwSize.Y > 1);
    const COORD start{0, 0};
    const COORD end{static_cast<SHORT>(before.dwSize.X - 1), static_cast<SHORT>(before.dwSize.Y - 1)};
    const WORD  changed = before.wAttributes ^ FOREGROUND_INTENSITY;
    for (const COORD cell : {start, end}) {
        DWORD count = 0;
        REQUIRE(WriteConsoleOutputCharacterW(output, L"X", 1, cell, &count) && count == 1);
        REQUIRE(WriteConsoleOutputAttribute(output, &changed, 1, cell, &count) && count == 1);
    }
    REQUIRE(SetConsoleCursorPosition(output, {2, 1}));
    REQUIRE(ege::clear_console());
    CONSOLE_SCREEN_BUFFER_INFO after{};
    REQUIRE(GetConsoleScreenBufferInfo(output, &after));
    REQUIRE(after.dwCursorPosition.X == 0 && after.dwCursorPosition.Y == 0);
    REQUIRE(after.wAttributes == before.wAttributes);
    for (const COORD cell : {start, end}) {
        wchar_t text  = 0;
        WORD    attr  = 0;
        DWORD   count = 0;
        REQUIRE(ReadConsoleOutputCharacterW(output, &text, 1, cell, &count) && count == 1);
        REQUIRE(text == L' ');
        REQUIRE(ReadConsoleOutputAttribute(output, &attr, 1, cell, &count) && count == 1);
        REQUIRE(attr == before.wAttributes);
    }
    return true;
}

bool checkConsole()
{
    DWORD process = 0;
    REQUIRE(GetConsoleProcessList(&process, 1) == 1 && process == GetCurrentProcessId());
    HWND window = GetConsoleWindow();
    REQUIRE(window && IsWindow(window));
    REQUIRE(!ege::init_console());
    REQUIRE(window == GetConsoleWindow());
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    REQUIRE(output != nullptr && output != INVALID_HANDLE_VALUE);
    const bool visible = IsWindowVisible(window) != FALSE;
    REQUIRE(ege::hide_console());
    REQUIRE(!IsWindowVisible(window));
    REQUIRE(checkBuffer(output));
    REQUIRE(ege::show_console());
    // A pseudoconsole may have a message-only HWND even when shown.
    REQUIRE(!visible || IsWindowVisible(window));
    return true;
}

bool run()
{
    REQUIRE(closed());
    for (int cycle = 0; cycle < 2; ++cycle) {
        // STARTF_USESTDHANDLES otherwise leaves CTest's redirected pipes in place
        // during AllocConsole. Null handles request fresh console handles for this process.
        REQUIRE(SetStdHandle(STD_INPUT_HANDLE, nullptr));
        REQUIRE(SetStdHandle(STD_OUTPUT_HANDLE, nullptr));
        REQUIRE(ege::init_console());
        const bool valid = checkConsole();
        REQUIRE(ege::close_console());
        REQUIRE(valid);
        REQUIRE(!GetConsoleWindow());
        REQUIRE(closed());
    }
    return true;
}
} // namespace

int main()
{
    // Only detach this test process. A hidden inherited console can have no HWND.
    const HANDLE input = GetStdHandle(STD_INPUT_HANDLE), output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD        mode          = 0;
    const bool   restoreInput  = !GetConsoleMode(input, &mode);
    const bool   restoreOutput = !GetConsoleMode(output, &mode);
    if ((!FreeConsole() && GetLastError() != ERROR_INVALID_HANDLE) || GetConsoleWindow()) {
        std::fputs("Unable to isolate the test console\n", stderr);
        return 77;
    }
    const bool ok = run();
    if (restoreInput) {
        SetStdHandle(STD_INPUT_HANDLE, input);
    }
    if (restoreOutput) {
        SetStdHandle(STD_OUTPUT_HANDLE, output);
    }
    if (ok && restoreOutput) {
        std::puts("win32.console checks passed");
    }
    return ok ? 0 : 1;
}
