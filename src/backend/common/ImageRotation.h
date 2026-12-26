#ifndef EGE_BACKEND_COMMON_IMAGE_ROTATION_H
#define EGE_BACKEND_COMMON_IMAGE_ROTATION_H

#include <algorithm>
#include <cmath>

namespace ege
{
namespace backend
{

struct ImageRotation
{
    struct Bounds { int left, top, right, bottom; };

    ImageRotation(int x, int y, int viewportX, int viewportY, float angle,
        float centerX, float centerY, float zoomX, float zoomY) :
        cosine(std::cos(angle)), sine(std::sin(angle)), centerX(centerX), centerY(centerY),
        zoomX(zoomX), zoomY(zoomY),
        originX(static_cast<double>(x) + viewportX + (centerX - std::round(static_cast<double>(centerX)))),
        originY(static_cast<double>(y) + viewportY + (centerY - std::round(static_cast<double>(centerY))))
    {}

    Bounds bounds(int width, int height, Bounds clip) const
    {
        if (clip.left >= clip.right || clip.top >= clip.bottom) return {0, 0, 0, 0};
        const double middleX = width * 0.5 - centerX, middleY = height * 0.5 - centerY;
        const double boundX = originX + zoomX * (cosine * middleX - sine * middleY);
        const double boundY = originY + zoomY * (sine * middleX + cosine * middleY);
        const double extentX = std::abs(zoomX) * (std::abs(cosine) * width + std::abs(sine) * height) * 0.5;
        const double extentY = std::abs(zoomY) * (std::abs(sine) * width + std::abs(cosine) * height) * 0.5;
        // Clip in floating point before converting even very large transforms to pixel coordinates.
        return {
            static_cast<int>(std::clamp(std::ceil(boundX - extentX), double(clip.left), double(clip.right))),
            static_cast<int>(std::clamp(std::ceil(boundY - extentY), double(clip.top), double(clip.bottom))),
            static_cast<int>(std::clamp(std::floor(boundX + extentX) + 1.0, double(clip.left), double(clip.right))),
            static_cast<int>(std::clamp(std::floor(boundY + extentY) + 1.0, double(clip.top), double(clip.bottom)))
        };
    }

    bool sourcePoint(int x, int y, int width, int height, float& sourceX, float& sourceY) const
    {
        const double dx = (x - originX) / zoomX, dy = (y - originY) / zoomY;
        const double sx = cosine * dx + sine * dy + centerX;
        const double sy = -sine * dx + cosine * dy + centerY;
        // Keep unit-scale edge sampling compatible while scaling covers the full geometric rectangle.
        const double edge = std::abs(zoomX) == 1.0 && std::abs(zoomY) == 1.0 ? -0.5 : 0.0;
        if (sx < edge || sy < edge || sx >= width + edge || sy >= height + edge) return false;
        sourceX = static_cast<float>(sx);
        sourceY = static_cast<float>(sy);
        return true;
    }

    double cosine, sine, centerX, centerY, zoomX, zoomY, originX, originY;
};

} // namespace backend
} // namespace ege

#endif
