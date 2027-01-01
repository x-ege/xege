#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    ege_enable_aa(true);
    setbkcolor(EGERGB(255, 245, 226));
    cleardevice();

    PIMAGE ink = newimage(136, 176);
    setbkcolor(EGERGB(26, 96, 192), ink);
    cleardevice(ink);

    // 在相同的橙色圆上叠印蓝色方块，只改变整体不透明度。
    const unsigned char alpha[] = {64, 144, 224};
    setfillcolor(EGERGB(255, 143, 83));
    for (int i = 0; i < 3; ++i) {
        int x = 160 + i * 200;
        ege_fillcircle(x - 22, 187, 82);
        putimage_alphablend(NULL, ink, x - 36, 170, alpha[i], COLORTYPE_RGB32);
    }
    delimage(ink);

    getch();
    closegraph();
    return 0;
}
