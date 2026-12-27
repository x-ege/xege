#include <graphics.h>

int main()
{
    initgraph(640, 400, INIT_DEFAULT);
    setbkcolor(EGERGB(207, 229, 245));
    cleardevice();

    // 源图是黑底上的橙色圆。
    PIMAGE img = newimage(160, 144);
    setbkcolor(BLACK, img);
    cleardevice(img);
    setfillcolor(EGERGB(248, 111, 70), img);
    solidcircle(80, 72, 56, img);

    // 上排保留黑底，下排跳过黑色像素。右列的混合强度都是 128。
    putimage(132, 40, img);
    putimage_alphablend(NULL, img, 348, 40, 128, COLORTYPE_RGB32);
    putimage_transparent(NULL, img, 132, 216, BLACK);
    putimage_alphatransparent(NULL, img, 348, 216, BLACK, 128);
    delimage(img);

    getch();
    closegraph();
    return 0;
}
