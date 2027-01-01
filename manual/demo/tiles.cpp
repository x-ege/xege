#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    PIMAGE tile = newimage(144, 150);
    ege_enable_aa(true, tile);
    setbkcolor(EGERGB(249, 232, 200), tile);
    cleardevice(tile);

    setfillcolor(EGERGB(32, 88, 150), tile);
    ege_fillcircle(0, 0, 108, tile);
    setfillcolor(EGERGB(255, 166, 62), tile);
    ege_fillcircle(0, 0, 56, tile);
    setfillcolor(EGERGB(10, 149, 132), tile);
    ege_fillcircle(144, 150, 72, tile);

    // 从图块生成纹理后，一次填满整张画布。
    ege_gentexture(true, tile);
    ege_setpattern_texture(tile, 0, 0, 144, 150);
    ege_fillrect(0, 0, 720, 450);
    ege_setpattern_none();
    delimage(tile);

    getch();
    closegraph();
    return 0;
}
