#include <graphics.h>

int main()
{
    initgraph(320, 200, INIT_DEFAULT);
    setbkcolor(WHITE);
    cleardevice();
    setfillcolor(EGERGB(37, 99, 235));
    solidcircle(160, 100, 64);
    getch();
    closegraph();
    return 0;
}
