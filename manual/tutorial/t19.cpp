#include <graphics.h>

int main()
{
    initgraph(640, 400, INIT_DEFAULT);
    setbkcolor(EGERGB(239, 244, 251));
    cleardevice();

    const color_t start = EGERGB(245, 95, 73);
    const color_t end = EGERGB(33, 98, 214);
    for (int i = 0; i < 360; ++i) {
        int y = 20 + i;
        // 左边从起始色过渡到终止色，右边沿色环走一圈。
        unsigned char alpha = i * 255 / 359;
        setcolor(colorblend(start, end, alpha));
        line(64, y, 303, y);
        setcolor(hsl2rgb(static_cast<float>(i), 0.75f, 0.56f));
        line(336, y, 575, y);
    }

    getch();
    closegraph();
    return 0;
}
