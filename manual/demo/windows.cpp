#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(255, 246, 227));
    cleardevice();

    for (int i = 0; i < 3; ++i) {
        int x = 72 + i * 198;
        setviewport(x, 80, x + 180, 370, true);
        // 以下坐标都相对视口左上角，越过边界的部分会被裁掉。
        setfillcolor(EGERGB(169, 221, 237));
        solidrect(0, 0, 180, 290);
        setfillcolor(EGERGB(255, 251, 216));
        solidcircle(30 + i * 60, 86, 55);
        setfillcolor(EGERGB(20, 102, 157));
        solidcircle(90, 332 - i * 32, 156);
    }
    setviewport(0, 0, 720, 450, true);

    getch();
    closegraph();
    return 0;
}
