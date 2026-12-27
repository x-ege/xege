#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    ege_enable_aa(true);
    setbkcolor(EGERGB(253, 221, 191));
    cleardevice();
    setfillcolor(EGERGB(91, 185, 192));
    ege_fillrect(0, 225, 720, 225);
    setfillcolor(EGERGB(255, 110, 68));
    ege_fillcircle(360, 225, 148);

    // 水面越往下越不透明。写入前，RGB 分量先乘以 a / 255。
    PIMAGE water = newimage(720, 225);
    color_t* pixels = getbuffer(water);
    for (int y = 0; y < 225; ++y) {
        const unsigned a = y * 255u / 224;
        const color_t blue = EGEARGB(a, 14 * a / 255, 68 * a / 255, 111 * a / 255);
        for (int x = 0; x < 720; ++x) {
            pixels[y * 720 + x] = blue;
        }
    }
    putimage_withalpha(NULL, water, 0, 225);
    delimage(water);

    getch();
    closegraph();
    return 0;
}
