#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(22, 45, 81));
    cleardevice();

    // 三条轨道共用圆心，每一圈的半径增加 55 像素。
    setcolor(EGERGB(93, 139, 184));
    setlinewidth(4);
    for (int r = 75; r <= 185; r += 55) {
        circle(360, 225, r);
    }

    setfillcolor(EGERGB(255, 201, 81));
    solidcircle(360, 225, 42);
    setfillcolor(EGERGB(96, 224, 194));
    solidcircle(315, 165, 13);
    setfillcolor(EGERGB(255, 126, 99));
    solidcircle(464, 147, 22);
    setfillcolor(EGERGB(125, 191, 255));
    solidcircle(212, 336, 28);

    getch();
    closegraph();
    return 0;
}
