#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(243, 245, 253));
    cleardevice();

    const int heights[] = {96, 172, 132, 252, 208};
    setlinewidth(3);
    setcolor(EGERGB(28, 58, 105));
    for (int i = 0; i < 5; ++i) {
        int x = 104 + i * 106;
        setfillcolor(i == 3 ? EGERGB(255, 183, 79) : EGERGB(105, 184, 238));
        bar3d(x, 360 - heights[i], x + 68, 360, 20, 1);
    }

    getch();
    closegraph();
    return 0;
}
