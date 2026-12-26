#include <graphics.h>

int main()
{
    initgraph(640, 480, INIT_ANIMATION);
    setfillcolor(EGERGB(37, 99, 235));

    const int radius = 40;
    int x = radius;
    int step = 4;
    while (is_run()) {
        cleardevice();
        solidcircle(x, 240, radius);
        x += step;
        if (x >= 640 - radius || x <= radius) {
            step = -step;
        }
        delay_fps(60);
    }
    closegraph();
    return 0;
}
