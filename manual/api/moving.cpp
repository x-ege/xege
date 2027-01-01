#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_ANIMATION);
    setbkcolor(EGERGB(234, 242, 255));
    setcolor(EGERGB(33, 98, 214));
    setlinewidth(14);

    int x = 0;
    while (is_run() && !kbhit()) {
        cleardevice();
        circle(x, 225, 72);
        x = (x + 5) % 720;
        delay_fps(60);
    }
    closegraph();
    return 0;
}
