#include <graphics.h>

int main()
{
    initgraph(640, 480, INIT_DEFAULT);
    setbkcolor(WHITE);
    cleardevice();

    setfillcolor(EGERGB(19, 115, 51));
    solidrect(80, 60, 200, 180);
    setviewport(280, 140, 560, 420, true);
    setfillcolor(EGERGB(26, 115, 232));
    solidcircle(140, 140, 100);

    getch();
    cleardevice();
    getch();
    closegraph();
    return 0;
}
