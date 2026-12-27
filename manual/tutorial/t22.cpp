#include <graphics.h>

int main()
{
    initgraph(640, 400, INIT_ANIMATION);
    setbkcolor(EGERGB(232, 240, 254));
    setcolor(EGERGB(19, 115, 51));
    setfillcolor(EGERGB(26, 115, 232));

    // x 表示圆的左边缘，绘制时加上半径得到圆心。
    int x = 0;
    while (is_run() && !kbhit()) {
        cleardevice();
        fillellipse(x + 100, 200, 100, 100);
        x = (x + 1) % 440;
        delay_fps(60);
    }
    closegraph();
    return 0;
}
