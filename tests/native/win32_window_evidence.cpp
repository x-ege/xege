#include <graphics.h>
#include <windows.h>

#include <atomic>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <thread>

namespace
{
constexpr int width = 160;
constexpr int height = 100;
constexpr std::uint32_t background = 0x001E4464;
constexpr std::uint32_t foreground = 0x00F2B328;
constexpr unsigned int success = 42;
std::atomic<int> closeCallbacks{0};

void closeHandler()
{
    ++closeCallbacks;
}

bool visibleDesktop()
{
    USEROBJECTFLAGS flags{};
    if (!GetUserObjectInformationW(GetProcessWindowStation(), UOI_FLAGS,
            &flags, sizeof(flags), nullptr) || !(flags.dwFlags & WSF_VISIBLE)) {
        return false;
    }
    const HDESK desk = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!desk) return false;
    CloseDesktop(desk);
    return GetSystemMetrics(SM_CXSCREEN) > width
        && GetSystemMetrics(SM_CYSCREEN) > height;
}

bool waitForClient(HWND hwnd, int w, int h)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    do {
        ege::delay_ms(10);
        RECT rectangle{};
        if (IsWindowVisible(hwnd) && GetClientRect(hwnd, &rectangle)
            && rectangle.right == w && rectangle.bottom == h
            && ege::getwidth() == w && ege::getheight() == h) {
            return true;
        }
    } while (std::chrono::steady_clock::now() < deadline);
    return false;
}

// Capture only this synthetic window's client DC, never the full desktop. A
// masked palette check rejects unrelated/occluding pixels before writing a file.
bool captureClient(HWND hwnd, const char* outputPath)
{
    const HDC source = GetDC(hwnd);
    if (!source) return false;
    const HDC target = CreateCompatibleDC(source);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height; // top-down rows
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    const HBITMAP image = target
        ? CreateDIBSection(source, &info, DIB_RGB_COLORS, &bits, nullptr, 0)
        : nullptr;
    HGDIOBJ previous = image ? SelectObject(target, image) : nullptr;
    bool ok = false;
    if (previous && previous != HGDI_ERROR
        && BitBlt(target, 0, 0, width, height, source, 0, 0, SRCCOPY)
        && GdiFlush()) {
        const auto* pixels = static_cast<const std::uint32_t*>(bits);
        bool palette = true;
        for (int i = 0; i < width * height; ++i) {
            const auto rgb = pixels[i] & 0x00FFFFFFU;
            if (rgb != background && rgb != foreground) {
                palette = false;
                break;
            }
        }
        if (palette && (pixels[10 * width + 10] & 0x00FFFFFFU) == background
            && (pixels[40 * width + 60] & 0x00FFFFFFU) == foreground) {
            BITMAPFILEHEADER file{};
            file.bfType = 0x4D42; // BM
            file.bfOffBits = sizeof(file) + sizeof(info.bmiHeader);
            file.bfSize = file.bfOffBits + width * height * sizeof(std::uint32_t);
            std::ofstream output(outputPath, std::ios::binary);
            output.write(reinterpret_cast<const char*>(&file), sizeof(file));
            output.write(reinterpret_cast<const char*>(&info.bmiHeader), sizeof(info.bmiHeader));
            output.write(reinterpret_cast<const char*>(bits),
                width * height * sizeof(std::uint32_t));
            output.close();
            ok = output.good();
        }
    }
    if (previous && previous != HGDI_ERROR) SelectObject(target, previous);
    if (image) DeleteObject(image);
    if (target) DeleteDC(target);
    ReleaseDC(hwnd, source);
    return ok;
}

int fail(const char* message)
{
    std::cerr << "Visible Win32 window evidence failed: " << message << '\n';
    if (IsWindow(ege::getHWnd())) ege::closegraph();
    return 1;
}
} // namespace

int main(int argc, char** argv)
{
    if (argc != 2) return 2;
    if (!visibleDesktop()) {
        std::cerr << "EGE_WIN_GUI_NO_DISPLAY: no accessible visible input desktop\n";
        return 77;
    }

    // The existing public re-init test exercises the flag/style matrix. This
    // test additionally asserts real HWND client geometry and presented pixels.
    ege::initgraph(96, 64, ege::INIT_NOBORDER | ege::INIT_TOPMOST
        | ege::INIT_NOFORCEEXIT | ege::INIT_RENDERMANUAL);
    const HWND hwnd = ege::getHWnd();
    if (!hwnd || !IsWindow(hwnd) || !waitForClient(hwnd, 96, 64)) {
        return fail("initial visible 96x64 client not observed");
    }
    ege::closegraph();
    if (IsWindowVisible(hwnd)) return fail("closegraph did not hide HWND");
    ege::initgraph(96, 64, ege::INIT_NOBORDER | ege::INIT_TOPMOST
        | ege::INIT_NOFORCEEXIT | ege::INIT_RENDERMANUAL);
    if (ege::getHWnd() != hwnd || !waitForClient(hwnd, 96, 64)) {
        return fail("hidden window did not reinitialize visibly");
    }
    ege::resizewindow(width, height);
    if (!waitForClient(hwnd, width, height)) {
        return fail("resized client HWND or backing canvas mismatch");
    }

    // A deterministic, synthetic two-colour image proves visible presentation.
    ege::setbkcolor(EGERGB(30, 68, 100));
    ege::cleardevice();
    ege::setfillcolor(EGERGB(242, 179, 40));
    ege::setcolor(EGERGB(242, 179, 40));
    ege::bar(40, 20, 110, 75);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    bool captured = false;
    do {
        ege::flushwindow();
        if (captureClient(hwnd, argv[1])) {
            captured = true;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    } while (std::chrono::steady_clock::now() < deadline);
    if (!captured) return fail("native client DC did not show expected rendered palette");

    // Real close request: callback must run precisely once without force-exit.
    ege::SetCloseHandler(closeHandler);
    if (!PostMessageW(hwnd, WM_CLOSE, 0, 0)) return fail("could not post native WM_CLOSE");
    const auto closeDeadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (IsWindow(hwnd) && std::chrono::steady_clock::now() < closeDeadline) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    if (IsWindow(hwnd) || ege::is_run() || closeCallbacks != 1) {
        return fail("native WM_CLOSE lifecycle or callback mismatch");
    }
    std::cout << "Win32 visible HWND reinit, resize " << width << "x" << height
              << ", presented palette, and native close passed\n";
    // Distinct sentinel prevents an accidental exit(0) looking like success.
    return success;
}
