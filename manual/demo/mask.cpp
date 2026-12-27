#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(239, 244, 252));
    cleardevice();

    PIMAGE picture = newimage(192, 192);
    setbkcolor(EGERGB(126, 209, 242), picture);
    cleardevice(picture);
    setfillcolor(EGERGB(36, 105, 181), picture);
    solidrect(0, 122, 192, 192, picture);
    const int sail[] = {100, 29, 100, 108, 42, 108};
    const int hull[] = {32, 116, 160, 116, 136, 144, 56, 144};
    setfillcolor(WHITE, picture);
    solidpoly(3, sail, picture);
    setfillcolor(EGERGB(255, 108, 63), picture);
    solidpoly(4, hull, picture);

    // 黑色遮住原图，白色让原图透出。
    PIMAGE mask = newimage(192, 192);
    setbkcolor(BLACK, mask);
    cleardevice(mask);
    setfillcolor(WHITE, mask);
    solidcircle(96, 96, 92, mask);
    putimage(40, 129, picture);
    putimage(264, 129, mask);
    putimage_alphafilter(NULL, picture, 488, 129, mask, 0, 0, 192, 192);
    delimage(mask);
    delimage(picture);

    getch();
    closegraph();
    return 0;
}
