#include <graphics.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <thread>

namespace
{
constexpr int width = 640;
constexpr int height = 512;

bool litNear(XImage* image, int x, int y, int radius = 3)
{
    const unsigned long rgbMask = image->red_mask | image->green_mask | image->blue_mask;
    for (int py = y - radius; py <= y + radius; ++py) {
        for (int px = x - radius; px <= x + radius; ++px) {
            if (px >= 0 && py >= 0 && px < image->width && py < image->height &&
                (XGetPixel(image, px, py) & rgbMask) != 0) return true;
        }
    }
    return false;
}

bool matchesCircle(XImage* image)
{
    // These diagonals remain on-screen even when the exact 400x400 box
    // touches the top and left client edges, as in the CLion Hello World.
    return litNear(image, 59, 59) && litNear(image, 341, 59) &&
        litNear(image, 59, 341) && litNear(image, 341, 341) &&
        !litNear(image, 200, 200) && !litNear(image, 420, 200) &&
        !litNear(image, 200, 420) && !litNear(image, 390, 390);
}

unsigned char channel(unsigned long pixel, unsigned long mask)
{
    if (!mask) return 0;
    while ((mask & 1UL) == 0) { mask >>= 1; pixel >>= 1; }
    return static_cast<unsigned char>(((pixel & mask) * 255UL) / mask);
}

bool saveEvidence(XImage* image)
{
    const std::filesystem::path directory(EGE_TEST_ARTIFACT_DIR);
    std::filesystem::create_directories(directory);
    std::ofstream out(directory / "ellipse-window.ppm", std::ios::binary);
    out << "P6\n" << image->width << ' ' << image->height << "\n255\n";
    for (int y = 0; y < image->height; ++y) {
        for (int x = 0; x < image->width; ++x) {
            const unsigned long pixel = XGetPixel(image, x, y);
            const unsigned char rgb[] = {channel(pixel, image->red_mask),
                channel(pixel, image->green_mask), channel(pixel, image->blue_mask)};
            out.write(reinterpret_cast<const char*>(rgb), sizeof(rgb));
        }
    }
    out.close();
    return out.good();
}
}

int main()
{
    // Keep the independent observation connection open from before initgraph.
    Display* observation = XOpenDisplay(nullptr);
    if (!observation) {
        std::fputs("X11 display unavailable\n", stderr);
        return 1;
    }
    ege::initgraph(width, height, ege::INIT_NOFORCEEXIT | ege::INIT_RENDERMANUAL);
    const ::Window window = static_cast<::Window>(
        reinterpret_cast<std::uintptr_t>(ege::getHWnd()));
    ege::setbkcolor(ege::BLACK);
    ege::cleardevice();
    ege::setcolor(ege::WHITE);
    ege::circle(200, 200, 200);
    ege::flushwindow();

    XImage* image = nullptr;
    bool passed = false;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
    do {
        ege::delay_ms(0);
        XWindowAttributes attrs{};
        if (window && XGetWindowAttributes(observation, window, &attrs) &&
            attrs.map_state == IsViewable && attrs.width == width && attrs.height == height) {
            if (image) XDestroyImage(image);
            image = XGetImage(observation, window, 0, 0, width, height, AllPlanes, ZPixmap);
            if (image && matchesCircle(image)) { passed = true; break; }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    } while (std::chrono::steady_clock::now() < deadline);
    const bool saved = image && saveEvidence(image);
    if (image) XDestroyImage(image);
    ege::closegraph();
    XCloseDisplay(observation);
    if (!passed || !saved) {
        std::fprintf(stderr, "X11 circle presentation failed (geometry=%d, evidence=%d)\n", passed, saved);
        return 1;
    }
    std::puts("X11 visible circle four quadrants and negative-space checks passed");
    return 0;
}
