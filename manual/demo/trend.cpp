#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(228, 246, 239));
    cleardevice();

    setcolor(EGERGB(180, 216, 203));
    setlinewidth(3);
    for (int y = 90; y <= 360; y += 90) {
        line(72, y, 648, y);
    }

    // 每个点占两个整数。按从左到右的顺序连接七个点。
    const int points[] = {96, 324, 184, 230, 272, 268, 360, 154,
                          448, 212, 536, 160, 624, 84};
    setcolor(EGERGB(12, 114, 101));
    setlinewidth(10);
    polyline(7, points);
    for (int i = 0; i < 7; ++i) {
        setfillcolor(i == 6 ? EGERGB(255, 126, 66) : getcolor());
        solidcircle(points[2 * i], points[2 * i + 1], 16);
    }

    getch();
    closegraph();
    return 0;
}
