#define NOMINMAX
#include <graphics.h>
#include <algorithm>
#include <cmath>

// X 向右，Y 向前，Z 向上。颜色也用三个分量表示，最后再转成屏幕颜色。
struct Vec {
    float x, y, z;
    Vec operator+(Vec b) const { return {x + b.x, y + b.y, z + b.z}; }
    Vec operator-(Vec b) const { return {x - b.x, y - b.y, z - b.z}; }
    Vec operator*(float k) const { return {x * k, y * k, z * k}; }
    float dot(Vec b) const { return x * b.x + y * b.y + z * b.z; }
    Vec unit() const { return *this * (1 / std::sqrt(dot(*this))); }
};

Vec tint(Vec a, Vec b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }

enum Material { Sky, White, Red, Green, Lamp, Silver, Gold, Glass };
struct Hit {
    float t = 100;
    Vec n = {};
    Material material = Sky;
    bool edge = false;
};

struct Sphere {
    Vec center;
    float radius;
    Material material;
};

const Sphere spheres[] = {{{-1.77f, -1.09f, 1.285f}, 1.285f, Silver},
                          {{1.89f, -1.41f, 1.11f}, 1.11f, Glass},
                          {{1.204f, 1.11f, 2.27f}, 0.93f, Gold}};

// 把光线投影到方块的三个局部坐标轴，求三个相交区间的交集。
void box(Hit& hit, Vec origin, Vec dir, Vec center, Vec size, float angle)
{
    float c = std::cos(angle), s = std::sin(angle);
    Vec axes[] = {{c, s, 0}, {-s, c, 0}, {0, 0, 1}};
    float half[] = {size.x / 2, size.y / 2, size.z / 2};
    float nearT = 0, farT = hit.t;
    Vec normal = {};
    Vec p = origin - center;
    for (int i = 0; i < 3; ++i) {
        float x = p.dot(axes[i]), v = dir.dot(axes[i]);
        if (std::abs(v) < 1e-6f) {
            if (std::abs(x) > half[i]) return;
            continue;
        }
        float mid = -x / v, span = half[i] / std::abs(v);
        if (mid - span > nearT) {
            nearT = mid - span;
            normal = axes[i] * (v < 0 ? 1.f : -1.f);
        }
        farT = std::min(farT, mid + span);
        if (nearT >= farT) return;
    }
    if (nearT < 0.001f) return;
    int faces = 0;
    for (int i = 0; i < 3; ++i)
        if (half[i] - std::abs((p + dir * nearT).dot(axes[i])) < 0.018f) ++faces;
    hit = {nearT, normal, White, faces > 1};
}

Hit objects(Vec origin, Vec dir)
{
    Hit hit;
    for (const Sphere& sphere : spheres) {
        Vec delta = sphere.center - origin;
        float b = delta.dot(dir);
        float h = b * b + sphere.radius * sphere.radius - delta.dot(delta);
        if (h < 0) continue;
        float t = b - std::sqrt(h);
        if (t < 0.001f) t = b + std::sqrt(h); // 从玻璃球内射出
        if (t > 0.001f && t < hit.t) hit = {t, (dir * t - delta).unit(), sphere.material};
    }
    box(hit, origin, dir, {-1.52f, 1.955f, 1.68f}, {2.03f, 1.96f, 3.36f}, 0.528f);
    box(hit, origin, dir, {1.22f, 1.18f, 0.67f}, {2.07f, 1.89f, 1.34f}, -0.35f);
    return hit;
}

Hit scene(Vec origin, Vec dir)
{
    Hit hit = objects(origin, dir);
    auto wall = [&](Vec n, float offset, Material material) {
        float v = dir.dot(n);
        if (v >= 0) return;
        float t = (offset - origin.dot(n)) / v;
        if (t > 0.001f && t < hit.t && origin.y + t * dir.y >= -4) hit = {t, n, material};
    };
    wall({1, 0, 0}, -4, Red);
    wall({-1, 0, 0}, -4, Green);
    wall({0, -1, 0}, -4, White);
    wall({0, 0, 1}, 0, White);
    wall({0, 0, -1}, -4.8f, White);
    Vec p = origin + dir * hit.t;
    if (hit.n.z == -1 && std::abs(p.x) < 1.65f && std::abs(p.y - 0.32f) < 1.18f)
        hit.material = Lamp;
    return hit;
}

// 墙面用等距网格，球面用经纬线。方块只显示棱边。
float grid(Vec p, Hit hit)
{
    Vec n = hit.n;
    if (hit.material >= Silver) {
        float u = std::atan2(n.y, n.x) * (16 / 3.141593f);
        float v = std::acos(std::clamp(n.z, -1.f, 1.f)) * (21 / 3.141593f);
        float distance = std::min(std::abs(u - std::round(u)), std::abs(v - std::round(v)));
        return std::clamp(1.5f - 32 * distance, 0.f, 1.f);
    }
    if (hit.edge) return 1;
    auto line = [](float x) { return std::max(0.f, 1 - 55 * std::abs(std::remainder(x, 0.8f))); };
    if (n.x != 0 && n.y != 0) return 0;
    return std::max(
        {n.x == 0 ? line(p.x) : 0, n.y == 0 ? line(p.y) : 0, n.z == 0 ? line(p.z) : 0});
}

// 用球在半球上占据的投影面积近似环境光遮蔽，压暗接触点附近的阴影。
float ambient(Vec p, Vec n)
{
    float light = 0.64f - 0.015f * p.x * p.x;
    for (const Sphere& sphere : spheres) {
        Vec d = sphere.center - p;
        if (n.dot(d) <= 0) continue;
        float area = sphere.radius * sphere.radius / d.dot(d);
        light *= 1 - 0.96f * area * n.dot(d.unit());
    }
    return light;
}

// 每次采样选取顶灯上的一个点。被场景中的物体遮住时只保留环境光。
float diffuse(Vec p, Vec n, Vec light)
{
    Vec d = light - p;
    float r2 = d.dot(d);
    if (n.dot(d) <= 0 || objects(p, d.unit()).t < std::sqrt(r2)) return 0;
    float intensity = 36 * n.dot(d) * d.z / (r2 * r2);
    return intensity / (1 + 0.83f * intensity);
}

Vec trace(Vec origin, Vec dir, Vec light, int depth, Vec* mesh = nullptr)
{
    Hit hit = scene(origin, dir);
    Vec p = origin + dir * hit.t, n = hit.n;
    if (hit.material == Sky) {
        // 房间外有一块反光板，形成镜面上的矩形高光。
        if (dir.y < 0) {
            Vec card = origin + dir * ((-5.8f - origin.y) / dir.y);
            if (std::abs(card.x + 3.25f) < 1.3f && std::abs(card.z - 4) < 3.5f)
                return {0.65f, 0.69f, 0.8f};
        }
        return {0.006f, 0.024f, 0.06f};
    }
    if (hit.material == Lamp) {
        if (mesh) *mesh = {1, 1, 1};
        return {4, 4, 4};
    }
    if (mesh || hit.material < Silver) {
        float power = diffuse(p, n, light), fill = ambient(p, n);
        if (mesh) {
            float ink = grid(p, hit);
            *mesh = Vec{0.012f, 0.048f, 0.11f} * ink +
                    Vec{0.66f, 0.76f, 0.88f} * ((1 - ink) * (fill + 0.7f * power));
        }
        if (hit.material == Red) return Vec{0.79f, 0.05f, 0.031f} * (fill + power);
        if (hit.material == Green) return Vec{0.056f, 0.57f, 0.16f} * (fill + power);
        if (hit.material == White) {
            Vec color = {0.76f, 0.73f, 0.69f};
            // 近似两侧有色墙面反射到白色物体上的光。
            float bounce = p.x * p.x / 25;
            if (p.x < 0)
                color = color + Vec{0.58f, -0.42f, -0.42f} * (bounce - std::min(n.x, 0.f));
            if (p.x > 0)
                color = color + Vec{-0.26f, 0.16f, -0.23f} * (bounce + std::max(n.x, 0.f));
            return color * (fill + power);
        }
    }
    if (depth == 0) return {0.08f, 0.08f, 0.08f};
    Vec reflected = trace(p, dir - n * (2 * dir.dot(n)), light, depth - 1);
    if (hit.material == Silver) return tint(reflected, {0.85f, 0.88f, 0.93f});
    if (hit.material == Gold) return tint(reflected, {0.95f, 0.49f, 0.14f});

    // 玻璃的入射面和出射面折射率比相反，掠射时反射更强。
    bool inside = dir.dot(n) > 0;
    if (inside) n = n * -1;
    float eta = inside ? 1.79f : 1 / 1.79f;
    float cosine = -dir.dot(n);
    float k = 1 - eta * eta * (1 - cosine * cosine);
    if (k <= 0) return reflected;
    Vec refracted = trace(p, dir * eta + n * (eta * cosine - std::sqrt(k)), light, depth - 1);
    float f = 0.08f + 0.92f * std::pow(1 - cosine, 5.f);
    return reflected * f + tint(refracted, {0.74f, 0.91f, 0.99f}) * (1 - f);
}

constexpr int width = 720, height = 450, samples = 5;

color_t rgb(Vec sum)
{
    auto channel = [](float x) {
        return int(255 * std::sqrt(std::clamp(x / (samples * samples), 0.f, 1.f)));
    };
    return EGERGB(channel(sum.x), channel(sum.y), channel(sum.z));
}

void render(color_t* image, color_t* mesh)
{
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Vec color = {}, wire = {};
            for (int j = 0; j < samples; ++j) {
                for (int i = 0; i < samples; ++i) {
                    float a = (i + 0.5f) / samples, b = (j + 0.5f) / samples;
                    float u = (x + a - width / 2) / 760.f, v = (height / 2 - y - b) / 760.f;
                    Vec ray = {u, 1 + v * 0.0366f, v - 0.0366f};
                    // 将子像素对应到灯面上的不同位置，错开采样点以减弱阴影条纹。
                    Vec light = {((i + b) / samples - 0.5f) * 3.3f,
                                 0.32f + ((j + 1 - a) / samples - 0.5f) * 2.36f, 4.8f};
                    Vec lines = {};
                    color = color + trace({0, -10.65f, 2.65f}, ray.unit(), light, 5, &lines);
                    wire = wire + lines;
                }
            }
            image[y * width + x] = rgb(color);
            mesh[y * width + x] = rgb(wire);
        }
    }
}

int main()
{
    initgraph(width, height, INIT_DEFAULT);
    PIMAGE image = newimage(width, height), mesh = newimage(width, height);
    PIMAGE split = newimage(width, height);
    color_t *pixels = getbuffer(image), *lines = getbuffer(mesh), *both = getbuffer(split);
    render(pixels, lines);

    // 只渲染一次，切换视图时直接显示缓存的像素。
    for (int y = 0; y < height; ++y) {
        int cut = int(width * (0.66f - 0.16f * y / height));
        for (int x = 0; x < width; ++x) {
            int i = y * width + x;
            both[i] =
                std::abs(x - cut) <= 1 ? EGERGB(255, 255, 255) : (x < cut ? pixels[i] : lines[i]);
        }
    }
    // 左右方向键分别看网格和渲染图，空格键回到对照图。
    PIMAGE view = split;
    while (is_run()) {
        putimage(0, 0, view);
        key_msg event = getkey();
        if (event.msg == key_msg_up) continue;
        int key = event.key;
        if (key == key_esc || key == 'x' || key == 'X') break;
        if (key == key_left || key == '1') view = mesh;
        if (key == key_right || key == '2') view = image;
        if (key == key_space || key == '3') view = split;
    }
    delimage(split);
    delimage(mesh);
    delimage(image);
    closegraph();
    return 0;
}
