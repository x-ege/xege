#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(226, 245, 243));
    cleardevice();

    setlinewidth(12);
    setcolor(EGERGB(18, 76, 96));
    rectangle(138, 76, 582, 374);
    setcolor(EGERGB(239, 103, 66));
    circle(360, 225, 96);
    setfillcolor(EGERGB(18, 76, 96));
    solidcircle(518, 132, 15);

    getch();
    closegraph();
    return 0;
}
