#include <graphics.h>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <chrono>
#include <cstring>

namespace {
constexpr int Width = 420;
constexpr int Height = 320;
using ege::color_t;
using ege::ege_point;

struct StrokeCase {
    const char* name;
    bool aa;
    int style;
    float width;
    ege::line_join_type join;
    ege::line_cap_type cap;
    float miter;
    ege::ege_transform_matrix matrix;
    bool clip;
    int shape;
    bool translucent;
};

// Both closed roundrects and open/closed paths deliberately span many tiles.
// A byte-level comparison against the pre-optimization source build can be
// performed via the optional output path (one raw buffer per case).
const StrokeCase cases[] = {
    {"roundrect-solid", false, PS_SOLID, 2, ege::LINEJOIN_MITER, ege::LINECAP_FLAT, 4,
        {1,0,0,1,0,0}, false, 0, false},
    {"roundrect-AA", true, PS_SOLID, 2, ege::LINEJOIN_MITER, ege::LINECAP_FLAT, 4,
        {1,0,0,1,0,0}, false, 0, true},
    {"roundrect-dash", true, PS_DASH, 3.25f, ege::LINEJOIN_BEVEL, ege::LINECAP_ROUND, 4,
        {1,0,0,1,0.25f,1.5f}, false, 0, true},
    {"roundrect-nonuniform", true, PS_DASHDOT, 1.5f, ege::LINEJOIN_ROUND, ege::LINECAP_SQUARE, 4,
        {0.86f,0.24f,-0.14f,0.75f,35,3}, false, 0, true},
    {"roundrect-reflected", false, PS_DOT, 4, ege::LINEJOIN_ROUND, ege::LINECAP_FLAT, 4,
        {-0.8f,0,0,0.9f,360,0}, true, 0, false},
    {"closed-poly-miter", true, PS_SOLID, 4, ege::LINEJOIN_MITER, ege::LINECAP_FLAT, 8,
        {1,0,0,1,0,0}, false, 1, true},
    {"closed-poly-bevel", false, PS_DASHDOTDOT, 5, ege::LINEJOIN_BEVEL, ege::LINECAP_SQUARE, 3,
        {1,0.15f,-0.2f,1,30,-8}, true, 1, false},
    {"closed-poly-round", true, PS_DASH, 0.75f, ege::LINEJOIN_ROUND, ege::LINECAP_ROUND, 3,
        {1,0,0,1,0,0}, false, 1, true},
    {"open-poly-round-cap", true, PS_SOLID, 6.5f, ege::LINEJOIN_ROUND, ege::LINECAP_ROUND, 4,
        {1,0,0,1,0,0}, true, 2, true},
    {"open-poly-square-cap", false, PS_DOT, 3, ege::LINEJOIN_MITER, ege::LINECAP_SQUARE, 4,
        {1,0.25f,0.1f,0.8f,-35,8}, false, 2, false},
    {"open-poly-flat-cap", true, PS_DASHDOT, 1, ege::LINEJOIN_BEVEL, ege::LINECAP_FLAT, 4,
        {1,0,0,1,0,0}, false, 2, true},
    {"extreme-width-fallback", false, PS_SOLID, 35, ege::LINEJOIN_MITER, ege::LINECAP_SQUARE, 8,
        {1,0,0,1,0,0}, true, 2, false},
    {"thin-stroke", true, PS_SOLID, 0.025f, ege::LINEJOIN_MITER, ege::LINECAP_ROUND, 4,
        {1.02f,0,0,0.96f,0.1f,0.2f}, false, 2, true},
    {"duplicate-degenerate-closed", true, PS_SOLID, 2.5f, ege::LINEJOIN_ROUND, ege::LINECAP_FLAT, 4,
        {0.9f,-0.25f,0.16f,0.95f,-6,30}, true, 3, true},
    {"rectangle-solid-AA", true, PS_SOLID, 2, ege::LINEJOIN_MITER, ege::LINECAP_FLAT, 4,
        {1,0,0,1,0,0}, false, 4, true},
    {"rectangle-dash", false, PS_DASHDOT, 4, ege::LINEJOIN_BEVEL, ege::LINECAP_SQUARE, 4,
        {1,0,0,1,0.375f,0.125f}, true, 4, false},
    {"rectangle-transformed-AA", true, PS_SOLID, 3, ege::LINEJOIN_ROUND, ege::LINECAP_ROUND, 4,
        {0.9f,-0.25f,0.16f,0.95f,-6,30}, true, 4, true},
};

uint64_t checksum(const color_t* pixels, size_t count)
{
    uint64_t result = UINT64_C(1469598103934665603);
    for (size_t index = 0; index < count; ++index) {
        result ^= static_cast<uint32_t>(pixels[index]);
        result *= UINT64_C(1099511628211);
    }
    return result;
}

bool render(const StrokeCase& c, std::FILE* output)
{
    const color_t background = EGERGB(22, 36, 53);
    ege::PIMAGE image = ege::newimage(Width, Height);
    if (!image) return false;
    ege::setbkcolor(background, image);
    ege::cleardevice(image);
    const uint64_t empty = checksum(ege::getbuffer(image), Width * Height);

    ege::ege_enable_aa(c.aa, image);
    ege::setcolor(c.translucent ? EGEARGB(96, 230, 105, 30) : EGERGB(230, 105, 30), image);
    ege::setlinestyle(c.style, 0, 1, image);
    ege::setlinewidth(c.width, image);
    ege::setlinejoin(c.join, c.miter, image);
    ege::setlinecap(c.cap, image);
    ege::ege_set_transform(&c.matrix, image);
    if (c.clip) ege::setviewport(16, 12, 370, 280, 1, image);

    const ege_point points[] = {
        {30,30},{155,40},{192,25},{205,100},{305,49},{350,130},
        {275,160},{343,254},{190,240},{143,275},{88,205},{24,175}};
    if (c.shape == 0) ege::ege_roundrect(30, 25, 320, 230, 18, 11, 24, 7, image);
    else if (c.shape == 1) ege::ege_drawpoly(12, points, image);
    else if (c.shape == 2) ege::ege_polyline(12, points, image);
    else if (c.shape == 4) ege::ege_rectangle(30, 25, 320, 230, image);
    else {
        std::vector<ege_point> duplicate(points, points + 12);
        duplicate.insert(duplicate.begin() + 4, duplicate[3]);
        duplicate.push_back(duplicate.front());
        ege::ege_drawpoly(static_cast<int>(duplicate.size()), duplicate.data(), image);
    }

    const color_t* pixels = ege::getbuffer(image);
    const uint64_t digest = checksum(pixels, Width * Height);
    std::printf("%s %016llx\n", c.name, static_cast<unsigned long long>(digest));
    bool ok = digest != empty;
    if (output) ok = std::fwrite(pixels, sizeof(*pixels), Width * Height, output) == Width * Height && ok;
    ege::delimage(image);
    return ok;
}

// The two outer bevel vertices can round to exactly the same float position
// at ordinary translated coordinates. A zero-area join must not add pixels
// far away, whether the rasterizer uses tiled or complete candidate scans.
bool verifyDegenerateBevelCrop()
{
    constexpr int Size = 256;
    auto render = [](bool clip) {
        ege::PIMAGE image = ege::newimage(Size, Size);
        if (!image) return image;
        ege::setbkcolor(BLACK, image);
        ege::cleardevice(image);
        ege::ege_enable_aa(false, image);
        ege::setcolor(WHITE, image);
        ege::setlinestyle(PS_SOLID, 0, 1, image);
        ege::setlinewidth(0.25f, image);
        ege::setlinejoin(ege::LINEJOIN_BEVEL, 4, image);
        ege::setlinecap(ege::LINECAP_FLAT, image);
        const ege::ege_transform_matrix transform = {1,0,0,1,-9999.5f,-9900.5f};
        ege::ege_set_transform(&transform, image);
        if (clip) ege::setviewport(0, 0, 16, Size, 1, image);
        const ege_point points[] = {
            {9900,10000},{10000,10000},{10100,10000.2f},
            {10100,10100},{9900,10100}};
        ege::ege_drawpoly(5, points, image);
        return image;
    };
    ege::PIMAGE full = render(false);
    ege::PIMAGE clipped = render(true);
    if (!full || !clipped) {
        if (full) ege::delimage(full);
        if (clipped) ege::delimage(clipped);
        return false;
    }
    const color_t* a = ege::getbuffer(full);
    const color_t* b = ege::getbuffer(clipped);
    int differences = 0;
    for (int y = 0; y < Size; ++y)
        for (int x = 0; x < 16; ++x)
            if (a[y * Size + x] != b[y * Size + x]) ++differences;
    const bool noPhantom = (a[115 * Size] & 0xffffffu) == 0 &&
        (b[115 * Size] & 0xffffffu) == 0;
    std::printf("Degenerate bevel crop differences=%d, no phantom=%d\n",
        differences, noPhantom);
    ege::delimage(full);
    ege::delimage(clipped);
    return differences == 0 && noPhantom;
}

}

int main(int argc, char** argv)
{
    if (argc == 2 && std::strcmp(argv[1], "--degenerate-bevel-crop") == 0)
        return verifyDegenerateBevelCrop() ? 0 : 1;
    if (argc == 2 && std::strcmp(argv[1], "--large-outline") == 0) {
        ege::PIMAGE image = ege::newimage(1480, 920);
        if (!image) return 1;
        ege::setbkcolor(BLACK, image);
        ege::cleardevice(image);
        ege::setcolor(WHITE, image);
        ege::setlinewidth(2, image);
        ege::ege_enable_aa(true, image);
        const auto start = std::chrono::steady_clock::now();
        ege::ege_roundrect(30, 30, 1400, 860, 20, image);
        const double elapsed = std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - start).count();
        const color_t* pixels = ege::getbuffer(image);
        bool ok = (pixels[30 * 1480 + 700] & 0xffffffu) != 0 &&
                  (pixels[400 * 1480 + 700] & 0xffffffu) == 0;
        ege::cleardevice(image);
        const auto rectStart = std::chrono::steady_clock::now();
        ege::ege_rectangle(30, 30, 1400, 860, image);
        const double rectElapsed = std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - rectStart).count();
        pixels = ege::getbuffer(image);
        ok = ok && (pixels[30 * 1480 + 700] & 0xffffffu) != 0 &&
                   (pixels[400 * 1480 + 700] & 0xffffffu) == 0;
        ege::delimage(image);
        std::printf("Large antialiased roundrect %.1f ms, rectangle %.1f ms\n", elapsed, rectElapsed);
        return ok ? 0 : 1;
    }
    std::FILE* output = argc == 2 ? std::fopen(argv[1], "wb") : nullptr;
    if (argc == 2 && !output) return 1;
    bool ok = true;
    for (const StrokeCase& c : cases) ok = render(c, output) && ok;
    if (output && std::fclose(output) != 0) ok = false;
    if (!ok) std::fprintf(stderr, "Stroke contract produced an empty image or failed to write pixels.\n");
    return ok ? 0 : 1;
}
