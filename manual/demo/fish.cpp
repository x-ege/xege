#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(207, 241, 239));
    cleardevice();

    const int body[] = {230, 225, 368, 109, 511, 148, 575, 225, 511, 302, 368, 341};
    const int tail[] = {129, 144, 230, 225, 129, 306};
    const int fin[] = {368, 225, 452, 225, 368, 302};
    setlinewidth(5);
    setcolor(EGERGB(21, 60, 83));
    setfillcolor(EGERGB(255, 188, 63));
    fillpoly(3, tail);
    setfillcolor(EGERGB(255, 123, 90));
    fillpoly(6, body);
    setfillcolor(EGERGB(255, 225, 162));
    fillpoly(3, fin);
    setfillcolor(getcolor());
    solidcircle(491, 195, 12);

    getch();
    closegraph();
    return 0;
}
