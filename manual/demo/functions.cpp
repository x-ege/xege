#include <graphics.h>
#include <cmath>
#include <initializer_list>

const color_t paper = EGERGB(248, 249, 250);
const color_t ink   = EGERGB(32, 33, 36);
const color_t blue  = EGERGB(11, 87, 208);
const color_t red   = EGERGB(205, 80, 39);

void drawCurves(float amplitude)
{
    // 原点在窗口中心，每个单位 52 像素，屏幕的 y 轴向下。
    const int ox = 360, oy = 225, unit = 52;
    setlinewidth(1);
    for (int i = -13; i <= 13; ++i) {
        setcolor(i % 2 ? EGERGB(218, 220, 224) : EGERGB(186, 189, 194));
        int d = i * unit / 2;
        ege_line(ox + d, 0, ox + d, 450);
        ege_line(0, oy + d, 720, oy + d);
    }

    setcolor(ink);
    setlinewidth(2);
    ege_line(0, oy, 712, oy);
    ege_line(ox, 450, ox, 8);
    for (int d : {-6, 6}) {
        ege_line(701, oy + d, 712, oy);
        ege_line(ox + d, 19, ox, 8);
    }

    // 每隔两个像素采样一次，分别连成两条曲线。
    ege_point sine[361], parabola[361];
    for (int i = 0; i <= 360; ++i) {
        float px = 2.0f * i;
        float x = (px - ox) / unit;
        sine[i] = {px, oy - unit * amplitude * std::sin(x)};
        parabola[i] = {px, oy - unit * (x * x / 3 - 2.5f)};
    }
    setlinewidth(4.5f);
    setcolor(red);
    ege_polyline(361, parabola);
    outtextxy(467, 67, L"y = x\u00b2/3 - 2.5");
    setcolor(blue);
    ege_polyline(361, sine);
    xyprintf(103, 405, "y = %.1f sin x", amplitude);

    setcolor(ink);
    for (int x : {-6, -4, -2, 2, 4, 6}) {
        int offset = (x == -6 || x == -4 || x == 2) ? 21 : -21;
        xyprintf(ox + x * unit, oy + offset, "%d", x);
    }
    for (int y : {-3, -2, -1, 1, 2, 3}) {
        xyprintf(ox + (y < 0 ? 23 : -19), oy - y * unit, "%d", y);
    }
    outtextxy(ox - 19, oy - 21, "0");
    outtextxy(704, oy + 21, "x");
    outtextxy(ox + 22, 28, "y");
}

// 波纹高度只与到中心的距离 r 有关。r = 0 时取 sin(r)/r 的极限 1。
ege_point project(float x, float y, float amplitude)
{
    float r = std::hypot(x, y);
    float z = r == 0 ? amplitude : amplitude * std::sin(r) / r;
    return {360 + 19.8f * x - 11.16f * y, 251.4f + 6.36f * x + 7.44f * y - 72 * z};
}

void drawSurface(float amplitude)
{
    setcolor(ink);
    setlinewidth(1.5f);
    ege_line(274, 113, 274, 57);
    ege_line(50, 277, 473, 412);
    ege_line(446, 404, 688, 243);
    outtextxy(492, 414, "x");
    outtextxy(701, 239, "y");
    outtextxy(274, 36, "z");
    outtextxy(109, 46, "z = A sin(r)/r");

    // 相邻两行按相反方向连接成带。由远及近填充，遮住背面的网格。
    const int n = 81;
    ege_point strip[2 * n];
    setfillcolor(paper);
    setcolor(blue);
    for (float y = -10; y < 10; y += 0.5f) {
        for (int i = 0; i < n; ++i) {
            float x = -10 + i * 0.25f;
            strip[i] = project(x, y, amplitude);
            strip[2 * n - 1 - i] = project(x, y + 0.5f, amplitude);
        }
        ege_fillpoly(2 * n, strip);
        ege_polyline(2 * n, strip);
        for (int i = 0; i < n; i += 4) {
            ege_point p = strip[i], q = strip[2 * n - 1 - i];
            ege_line(p.x, p.y, q.x, q.y);
        }
    }

    ege_point peak = project(0, 0, amplitude);
    setcolor(ink);
    ege_line(peak.x, peak.y, 413, 63);
    ege_line(413, 63, 505, 63);
    xyprintf(459, 44, "A = %.1f", amplitude);
    setfillcolor(paper);
    ege_fillcircle(peak.x, peak.y, 8);
    setfillcolor(red);
    ege_fillcircle(peak.x, peak.y, 6);
}

int main()
{
    initgraph(720, 450, INIT_ANIMATION);
    setbkcolor(paper);
    ege_enable_aa(true);
    setlinejoin(LINEJOIN_ROUND);
    setbkmode(TRANSPARENT);
    setfont(20, 0, "Courier New");
    settextjustify(CENTER_TEXT, CENTER_TEXT);

    bool surface = false;
    int level = 20;  // 每格 0.1，振幅范围为 0.0 到 2.5。
    while (is_run()) {
        // 按住方向键时先读完积压的输入，只绘制最后一个振幅。
        if (!kbhit()) {
            cleardevice();
            if (surface) {
                drawSurface(level / 10.0f);
            } else {
                drawCurves(level / 10.0f);
            }
            delay_ms(0);
        }

        // getch 返回的方向键带有 0x100 标记。
        int key = getch();
        if (key == key_esc || key == 'x') break;
        if (key == key_space) surface = !surface;
        if (key == key_up + 0x100 && level < 25) ++level;
        if (key == key_down + 0x100 && level > 0) --level;
    }
    closegraph();
    return 0;
}
