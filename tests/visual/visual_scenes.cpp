#include "test_support.h"
#include "text_samples.h"

#include <cmath>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

namespace
{

using ege::color_t;
const color_t background = EGERGB(20, 24, 32);
const color_t guide      = EGERGB(96, 112, 128);
const color_t red        = EGERGB(255, 0, 0);
const color_t green      = EGERGB(0, 255, 0);
const color_t blue       = EGERGB(0, 0, 255);
const color_t yellow     = EGERGB(255, 255, 0);
const color_t cyan       = EGERGB(0, 224, 224);
const color_t white      = EGERGB(255, 255, 255);
const color_t magenta    = EGERGB(255, 0, 255);
const float   halfPi     = 1.5707963267948966f;

bool prepare(ege::PIMAGE image, int width, int height)
{
    if (!ege_test::checkedBuffer("scene canvas", image, width, height)) {
        return false;
    }
    ege::setbkcolor(background, image);
    ege::cleardevice(image);
    ege::setviewport(0, 0, width, height, 1, image);
    ege::ege_transform_reset(image);
    ege::ege_enable_aa(false, image);
    ege::setlinestyle(PS_SOLID, 0, 1, image);
    return true;
}

std::vector<color_t> snapshot(ege::PCIMAGE image)
{
    const int      width = ege::getwidth(image), height = ege::getheight(image);
    const color_t* pixels = ege_test::checkedBuffer("snapshot", image, width, height);
    return pixels ? std::vector<color_t>(pixels, pixels + width * height) : std::vector<color_t>();
}

void compare(const char* input, ege::PCIMAGE image, int width, int height, const std::vector<color_t>& before, int left,
    int top, int right, int bottom, color_t mask = 0xffffffffU)
{
    const color_t* pixels = ege_test::checkedBuffer(input, image, width, height);
    if (!pixels || !EGE_CHECK_EQ(before.size(), static_cast<std::size_t>(width * height))) {
        return;
    }
    int differences = 0;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (x >= left && x < right && y >= top && y < bottom) {
                continue;
            }
            const int index = y * width + x;
            if ((pixels[index] & mask) == (before[index] & mask)) {
                continue;
            }
            if (++differences == 1) {
                std::cerr << input << " at (" << x << ',' << y << ") expected=0x" << std::hex << (before[index] & mask)
                          << " actual=0x" << (pixels[index] & mask) << std::dec << '\n';
            }
        }
    }
    EGE_CHECK_EQ(differences, 0);
}

bool rgbMatches(color_t actual, color_t expected, int tolerance)
{
    for (int shift = 0; shift <= 16; shift += 8) {
        const int difference = static_cast<int>((actual >> shift) & 255) - static_cast<int>((expected >> shift) & 255);
        if (std::abs(difference) > tolerance) {
            return false;
        }
    }
    return true;
}

void point(const char* input, ege::PCIMAGE image, int x, int y, color_t expected, int tolerance = 0)
{
    const int      width = ege::getwidth(image), height = ege::getheight(image);
    const color_t* pixels = ege_test::checkedBuffer(input, image, width, height);
    if (!pixels || !EGE_CHECK(x >= 0 && x < width && y >= 0 && y < height)) {
        return;
    }
    const color_t actual = pixels[y * width + x];
    if (!EGE_CHECK(rgbMatches(actual, expected, tolerance))) {
        std::cerr << input << " RGB at (" << x << ',' << y << ") expected=0x" << std::hex << (expected & 0xffffffU)
                  << " actual=0x" << (actual & 0xffffffU) << std::dec << " tolerance=" << tolerance << '\n';
    }
}

void frame(ege::PIMAGE image, int left, int top, int right, int bottom)
{
    ege::setlinecolor(guide, image);
    ege::rectangle(left, top, right, bottom, image);
}

void visibleChanges(
    const char* input, ege::PCIMAGE image, const std::vector<color_t>& before, int left, int top, int right, int bottom)
{
    const int      width = 720, height = 360;
    const color_t* pixels = ege_test::checkedBuffer(input, image, width, height);
    if (!pixels || !EGE_CHECK_EQ(before.size(), static_cast<std::size_t>(width * height))) {
        return;
    }
    for (int y = top; y < bottom; ++y) {
        for (int x = left; x < right; ++x) {
            const int i = y * width + x;
            if (((pixels[i] ^ before[i]) & 0xffffffU) != 0) {
                return;
            }
        }
    }
    std::cerr << input << " has no visible text in region (" << left << ',' << top << ',' << right << ',' << bottom
              << ")\n";
    ++ege_test::failures();
}

void saveAndReload(ege::PCIMAGE image, const std::string& output)
{
    const int                  width = ege::getwidth(image), height = ege::getheight(image);
    const std::vector<color_t> before = snapshot(image);
    if (!ege_test::saveReportPng(image, output)) {
        return;
    }
    compare("source after PNG save", image, width, height, before, 0, 0, 0, 0);
    ege_test::Image decoded(1, 1);
    if (!EGE_CHECK(decoded.value != nullptr) || !EGE_CHECK_EQ(ege::getimage(decoded.value, output.c_str()), ege::grOk))
    {
        return;
    }
    compare("PNG RGB round trip", decoded.value, width, height, before, 0, 0, 0, 0, 0xffffffU);
    std::cout << "artifact=" << output << " size=" << width << 'x' << height << '\n';
}

void checkAlphaPanel(const char* name, ege::PCIMAGE image, int left, int top, const int (&reds)[5], int tolerance)
{
    const color_t* pixels = ege_test::checkedBuffer(name, image, 320, 208);
    if (!pixels) {
        return;
    }
    int differences = 0;
    for (int y = top; y < top + 64; ++y) {
        for (int x = left; x < left + 120; ++x) {
            const int     redValue = reds[(x - left) / 24];
            const color_t expected = EGERGB(redValue, 0, 255 - redValue);
            if (!rgbMatches(pixels[y * 320 + x], expected, tolerance) && ++differences == 1) {
                point(name, image, x, y, expected, tolerance);
            }
        }
    }
    if (differences) {
        std::cerr << name << " panel at (" << left << ',' << top << ") differences=" << differences << '\n';
    }
}

void alphaScene(const std::string& output)
{
    ege_test::Image image(320, 208), source(120, 64);
    if (!prepare(image.value, 320, 208) || !prepare(source.value, 120, 64)) {
        return;
    }
    const int alphas[]  = {0, 64, 128, 192, 255};
    const int halfRed[] = {0, 32, 64, 96, 128};
    for (int row = 0; row < 2; ++row) {
        for (int column = 0; column < 2; ++column) {
            const int left = 24 + column * 152, top = 24 + row * 96;
            ege::setfillcolor(blue, image.value);
            ege::ege_fillrect(static_cast<float>(left), static_cast<float>(top), 120, 64, image.value);
            frame(image.value, left - 3, top - 3, left + 122, top + 66);
            color_t* pixels = ege::getbuffer(source.value);
            if (!EGE_CHECK(pixels != nullptr)) {
                return;
            }
            for (int y = 0; y < 64; ++y) {
                for (int x = 0; x < 120; ++x) {
                    const int alpha     = alphas[x / 24];
                    pixels[y * 120 + x] = EGEARGB(alpha, column == 0 ? 255 : alpha, 0, 0);
                }
            }
            const std::vector<color_t> sourceBefore = snapshot(source.value);
            const std::vector<color_t> before       = snapshot(image.value);
            EGE_CHECK_EQ(ege::putimage_alphablend(image.value, source.value, left, top,
                             static_cast<unsigned char>(row == 0 ? 255 : 128),
                             column == 0 ? ege::COLORTYPE_ARGB32 : ege::COLORTYPE_PRGB32),
                ege::grOk);
            compare("alpha source unchanged", source.value, 120, 64, sourceBefore, 0, 0, 0, 0);
            compare("alpha outside panel", image.value, 320, 208, before, left, top, left + 120, top + 64);
#ifdef _WIN32
            const int tolerance = column == 1 ? 1 : 0;
#else
            const int tolerance = 0;
#endif
            checkAlphaPanel(
                column == 0 ? "ARGB32" : "PRGB32", image.value, left, top, row == 0 ? alphas : halfRed, tolerance);
        }
    }
    point("alpha outside", image.value, 0, 0, background);
    saveAndReload(image.value, output);
}

void clipScene(const std::string& output)
{
    ege_test::Image image(320, 224);
    if (!prepare(image.value, 320, 224)) {
        return;
    }
    frame(image.value, 45, 37, 274, 186);
    ege::setfillcolor(EGERGB(40, 48, 64), image.value);
    ege::ege_fillrect(48, 40, 224, 144, image.value);
    const std::vector<color_t> before = snapshot(image.value);
    ege::setviewport(48, 40, 272, 184, 1, image.value);
    ege_test::checkViewport("clip scene", image.value, 48, 40, 272, 184, 1);
    const int points[][2] = {{-1, 32}, {0, 32}, {224, 32}, {223, 32}, {32, -1}, {32, 0}, {32, 144}, {32, 143}};
    for (const auto& p : points) {
        ege::putpixel(p[0], p[1], red, image.value);
    }
    ege::setlinecolor(cyan, image.value);
    ege::line(-24, 56, 248, 56, image.value);
    ege::line(72, -24, 72, 168, image.value);
    ege::setfillcolor(yellow, image.value);
    ege::ege_fillrect(-16, 82, 32, 20, image.value);
    ege::ege_fillrect(208, 82, 32, 20, image.value);
    ege::setfillcolor(green, image.value);
    ege::ege_fillrect(112, -16, 24, 32, image.value);
    ege::ege_fillrect(112, 128, 24, 32, image.value);
    compare("clip outside viewport", image.value, 320, 224, before, 48, 40, 272, 184);
    for (const auto& p : points) {
        const bool inside = p[0] >= 0 && p[0] < 224 && p[1] >= 0 && p[1] < 144;
        point("clip four-edge points", image.value, p[0] + 48, p[1] + 40, inside ? red : background);
    }
    point("clip horizontal line left", image.value, 48, 96, cyan);
    point("clip horizontal line right", image.value, 271, 96, cyan);
    point("clip vertical line top", image.value, 120, 40, cyan);
    point("clip vertical line bottom", image.value, 120, 183, cyan);
    point("clip left rectangle", image.value, 48, 130, yellow);
    point("clip right rectangle", image.value, 271, 130, yellow);
    point("clip top rectangle", image.value, 172, 40, green);
    point("clip bottom rectangle", image.value, 172, 183, green);
    ege::setviewport(0, 0, 320, 224, 1, image.value);
    saveAndReload(image.value, output);
}

void rotateScene(const std::string& output)
{
    ege_test::Image image(384, 240), source(48, 48), rectangle(64, 32);
    if (!prepare(image.value, 384, 240) || !prepare(source.value, 48, 48) || !prepare(rectangle.value, 64, 32)) {
        return;
    }
    color_t* pixels      = ege::getbuffer(source.value);
    color_t* rectangular = ege::getbuffer(rectangle.value);
    if (!EGE_CHECK(pixels && rectangular)) {
        return;
    }
    const color_t quadrants[2][2] = {{red, green}, {blue, yellow}};
    for (int y = 0; y < 48; ++y) {
        for (int x = 0; x < 48; ++x) {
            pixels[y * 48 + x] = quadrants[y / 24][x / 24];
            if (x >= 18 && x <= 30 && y >= 18 && y <= 30) {
                pixels[y * 48 + x] = white;
            }
            if (x >= 36 && x <= 44 && y >= 21 && y <= 27) {
                pixels[y * 48 + x] = magenta;
            }
        }
    }
    for (int y = 0; y < 32; ++y) {
        for (int x = 0; x < 64; ++x) {
            rectangular[y * 64 + x] = x < 32 ? red : green;
        }
    }
    const std::vector<color_t> sourceBefore    = snapshot(source.value);
    const std::vector<color_t> rectangleBefore = snapshot(rectangle.value);
    if (!EGE_CHECK_EQ(sourceBefore.size(), 48U * 48U) || !EGE_CHECK_EQ(rectangleBefore.size(), 64U * 32U)) {
        return;
    }
    const int centers[] = {64, 176, 304};
    for (int column = 0; column < 3; ++column) {
        const int zoom = column == 2 ? 2 : 1, extent = 24 * zoom;
        frame(
            image.value, centers[column] - extent - 3, 64 - extent - 3, centers[column] + extent + 2, 64 + extent + 2);
        ege::setlinecolor(white, image.value);
        ege::line(centers[column], 64 - extent - 8, centers[column], 64 - extent - 4, image.value);
        ege::line(centers[column] - extent - 8, 64, centers[column] - extent - 4, 64, image.value);
        const std::vector<color_t> before = snapshot(image.value);
        if (column == 0) {
            ege::putimage(image.value, 40, 40, source.value, SRCCOPY);
        } else if (column == 1) {
            EGE_CHECK_EQ(ege::putimage_rotate(
                             image.value, source.value, centers[column], 64, 0.5f, 0.5f, halfPi, false, -1, false),
                ege::grOk);
        } else {
            EGE_CHECK_EQ(ege::putimage_rotatezoom(
                             image.value, source.value, centers[column], 64, 0.5f, 0.5f, halfPi, 2, false, -1, false),
                ege::grOk);
        }
        compare("rotate outside expected bounds", image.value, 384, 240, before, centers[column] - extent, 64 - extent,
            centers[column] + extent + 1, 64 + extent + 1);
        const int markers[][2] = {{-15, -15}, {15, -15}, {-15, 15}, {15, 15}, {0, 0}, {16, 0}};
        for (const auto& p : markers) {
            const int dx = column == 0 ? p[0] : -p[1], dy = column == 0 ? p[1] : p[0];
            point("quarter-turn quadrant/center/direction", image.value, centers[column] + dx * zoom, 64 + dy * zoom,
                sourceBefore[(24 + p[1]) * 48 + 24 + p[0]]);
        }
    }
    frame(image.value, 29, 173, 98, 210);
    ege::putimage(image.value, 32, 176, rectangle.value, SRCCOPY);
    frame(image.value, 157, 157, 194, 226);
    const std::vector<color_t> before = snapshot(image.value);
    EGE_CHECK_EQ(
        ege::putimage_rotate(image.value, rectangle.value, 176, 192, 0.5f, 0.5f, halfPi, false, -1, false), ege::grOk);
    compare("rectangular rotate outside", image.value, 384, 240, before, 160, 160, 193, 225);
    point("rectangular rotate upper half", image.value, 176, 168, red);
    point("rectangular rotate lower half", image.value, 176, 216, green);
    compare("rotate source unchanged", source.value, 48, 48, sourceBefore, 0, 0, 0, 0);
    compare("rectangle source unchanged", rectangle.value, 64, 32, rectangleBefore, 0, 0, 0, 0);
    saveAndReload(image.value, output);
}

void bounds(const ege::ege_path* path, float x, float y, float width, float height)
{
    const ege::ege_rect actual = ege::ege_path_getbounds(path);
    if (!EGE_CHECK(std::abs(actual.x - x) <= 0.01f && std::abs(actual.y - y) <= 0.01f &&
            std::abs(actual.w - width) <= 0.01f && std::abs(actual.h - height) <= 0.01f))
    {
        std::cerr << "path bounds expected=(" << x << ',' << y << ',' << width << ',' << height << ") actual=("
                  << actual.x << ',' << actual.y << ',' << actual.w << ',' << actual.h << ")\n";
    }
}

void pathScene(const std::string& output)
{
    ege_test::Image image(360, 240);
    if (!prepare(image.value, 360, 240)) {
        return;
    }
    std::unique_ptr<ege::ege_path, void (*)(const ege::ege_path*)> original(
        ege::ege_path_create(), ege::ege_path_destroy);
    if (!EGE_CHECK(original != nullptr)) {
        return;
    }
    const ege::ege_point vertices[] = {{12, 12}, {68, 12}, {68, 28}, {44, 28}, {44, 52}, {12, 52}};
    ege::ege_path_addpolygon(original.get(), 6, vertices);
    std::unique_ptr<ege::ege_path, void (*)(const ege::ege_path*)> transformed(
        ege::ege_path_clone(original.get()), ege::ege_path_destroy);
    if (!EGE_CHECK(transformed != nullptr)) {
        return;
    }
    const ege::ege_transform_matrix shift = {1, 0, 0, 1, 5, 7};
    ege::ege_path_transform(transformed.get(), &shift);
    bounds(original.get(), 12, 12, 56, 40);
    bounds(transformed.get(), 17, 19, 56, 40);
    frame(image.value, 29, 21, 330, 218);
    frame(image.value, 41, 33, 102, 78);
    frame(image.value, 190, 118, 235, 179);
    const std::vector<color_t> before = snapshot(image.value);
    ege::setviewport(32, 24, 328, 216, 1, image.value);
    ege::setfillcolor(cyan, image.value);
    ege::setlinecolor(white, image.value);
    ege::ege_fillpath(original.get(), image.value);
    ege::ege_drawpath(original.get(), image.value);
    ege::ege_transform_rotate(90, image.value);
    ege::ege_transform_translate(80, -220, image.value);
    const ege::ege_point result = ege::ege_transform_calc(25, 27, image.value);
    if (!EGE_CHECK(std::abs(result.x - 193) <= 0.01f && std::abs(result.y - 105) <= 0.01f)) {
        std::cerr << "rotate then translate (25,27) expected=(193,105) actual=(" << result.x << ',' << result.y
                  << ")\n";
    }
    ege::setfillcolor(EGERGB(255, 144, 32), image.value);
    ege::ege_fillpath(transformed.get(), image.value);
    ege::ege_drawpath(transformed.get(), image.value);
    point("original path fill", image.value, 52, 44, cyan);
    point("transformed path fill plus viewport", image.value, 225, 129, EGERGB(255, 144, 32));
    point("original path notch", image.value, 92, 68, background);
    point("transformed path notch", image.value, 201, 169, background);
    compare("path outside viewport", image.value, 360, 240, before, 32, 24, 328, 216);
    ege::ege_transform_reset(image.value);
    ege::setviewport(0, 0, 360, 240, 1, image.value);
    bounds(original.get(), 12, 12, 56, 40);
    saveAndReload(image.value, output);
}

void textScene(const std::string& output)
{
    namespace samples = ege::test::text_samples;
    ege_test::Image image(720, 360);
    if (!prepare(image.value, 720, 360)) {
        return;
    }
    ege::setfont(samples::kFontHeight, 0, samples::kFontFace, image.value);
    ege::setbkmode(TRANSPARENT, image.value);
    const int horizontal[] = {ege::LEFT_TEXT, ege::CENTER_TEXT, ege::RIGHT_TEXT};
    const int vertical[]   = {ege::TOP_TEXT, ege::CENTER_TEXT, ege::BOTTOM_TEXT};
    for (int row = 0; row < 3; ++row) {
        const wchar_t* text  = samples::kSamples[row].text;
        const int      width = ege::textwidth(text, image.value), height = ege::textheight(text, image.value);
        EGE_CHECK(width > 0 && height > 0);
        for (int column = 0; column < 3; ++column) {
            const int x = 120 + column * 240, y = 64 + row * 80;
            const int left = x - (column == 0 ? 0 : column == 1 ? width / 2 : width);
            const int top  = y - (column == 0 ? 0 : column == 1 ? height / 2 : height);
            frame(image.value, left - 3, top - 3, left + width + 2, top + height + 2);
            ege::setlinecolor(EGERGB(192, 96, 48), image.value);
            ege::line(x - 12, y, x + 12, y, image.value);
            ege::line(x, y - 12, x, y + 12, image.value);
            const std::vector<color_t> before = snapshot(image.value);
            ege::setcolor(white, image.value);
            ege::settextjustify(horizontal[column], vertical[column], image.value);
            ege::outtextxy(x, y, text, image.value);
            visibleChanges(samples::kSamples[row].name, image.value, before, column * 240, row * 80 + 24,
                (column + 1) * 240, row * 80 + 104);
        }
    }
    frame(image.value, 277, 285, 442, 338);
    const std::vector<color_t> before = snapshot(image.value);
    ege::setviewport(280, 288, 440, 336, 1, image.value);
    ege::settextjustify(ege::LEFT_TEXT, ege::TOP_TEXT, image.value);
    ege::outtextxy(-24, -8, samples::kSamples[2].text, image.value);
    compare("text clip outside", image.value, 720, 360, before, 280, 288, 440, 336);
    visibleChanges("text clip inside", image.value, before, 280, 288, 440, 336);
    ege::setviewport(0, 0, 720, 360, 1, image.value);
    const std::vector<color_t> emptyBefore = snapshot(image.value);
    ege::outtextxy(32, 304, samples::kSamples[3].text, image.value);
    compare("empty text unchanged", image.value, 720, 360, emptyBefore, 0, 0, 0, 0);
    std::cout << "font=" << samples::kFontFace << " height=" << samples::kFontHeight << " width=0 offscreen-scale=1\n";
    saveAndReload(image.value, output);
}

} // namespace

int main(int argc, char** argv)
{
    if (argc != 2) {
        std::cerr << "usage: ege_visual_scenes alpha|clip|rotate|path|text\n";
        return 2;
    }

    const struct
    {
        const char* name;
        void (*draw)(const std::string&);
    } scenes[] = {
        {"alpha", alphaScene}, {"clip", clipScene}, {"rotate", rotateScene}, {"path", pathScene}, {"text", textScene}};

    for (const auto& scene : scenes) {
        if (std::strcmp(argv[1], scene.name) == 0) {
            const std::string output = std::string(scene.name) + ".actual.png";
            if (!ege_test::removeOutput(output.c_str())) {
                return 1;
            }
            ege_test::reportArtifactDirectory(std::string("visual.") + scene.name);
            scene.draw(output);
            return ege_test::finish((std::string("visual.") + scene.name).c_str());
        }
    }
    std::cerr << "unknown visual scene=" << argv[1] << '\n';
    return 2;
}
