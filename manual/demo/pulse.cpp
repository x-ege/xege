#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(237, 246, 255));
    cleardevice();

    // 取同一条水平中线，向上和向下各延伸一半高度。
    const int half[] = {46, 90, 138, 74, 172, 118, 56, 102, 36};
    for (int i = 0; i < 9; ++i) {
        int x = 120 + 60 * i;
        setfillcolor(i == 4 ? EGERGB(254, 120, 72) : EGERGB(37, 103, 198));
        solidroundrect(x - 20, 225 - half[i], x + 20, 225 + half[i], 20);
    }

    getch();
    closegraph();
    return 0;
}
