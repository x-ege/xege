#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(237, 243, 249));
    cleardevice();

    PIMAGE tile = newimage(256, 256);
    const color_t colors[] = {EGERGB(37, 91, 179), EGERGB(255, 174, 51),
                              EGERGB(23, 157, 125), EGERGB(241, 103, 84)};
    for (int i = 0; i < 4; ++i) {
        int x = i % 2 * 128;
        int y = i / 2 * 128;
        setfillcolor(colors[i], tile);
        solidrect(x, y, x + 128, y + 128, tile);
    }
    setfillcolor(WHITE, tile);
    solidcircle(128, 128, 72, tile);
    putimage(80, 97, tile);

    // 左边保留原图，在同一块缓冲区里逐个像素转为灰度。
    color_t* pixels = getbuffer(tile);
    for (int i = 0; i < 256 * 256; ++i) {
        pixels[i] = rgb2gray(pixels[i]);
    }
    putimage(384, 97, tile);
    delimage(tile);

    getch();
    closegraph();
    return 0;
}
