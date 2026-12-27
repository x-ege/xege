#include <graphics.h>

// lorikeet.jpg 裁自 Shea Walsh 的 Rainbow_Lorikeet2022.jpg，照片及改图采用 CC BY-SA 4.0。
// https://commons.wikimedia.org/wiki/File:Rainbow_Lorikeet2022.jpg
int main()
{
    const int width = 720, height = 450, block = 30;
    static_assert(width % block == 0 && height % block == 0, "Use whole mosaic blocks");
    initgraph(width, height, INIT_DEFAULT);
    PIMAGE photo = newimage();
    if (getimage(photo, "lorikeet.jpg") != grOk ||
        getwidth(photo) != width || getheight(photo) != height) {
        outtextxy(20, 20, "Expected lorikeet.jpg (720 x 450) in the working directory.");
        delimage(photo);
        getch();
        closegraph();
        return 1;
    }

    // 在小图上做几次邻域模糊，放大后过渡更柔和。
    PIMAGE small = newimage(width / 3, height / 3);
    ege_drawimage(photo, 0, 0, width / 3, height / 3, 0, 0, width, height, small);
    for (int i = 0; i < 12; ++i) {
        imagefilter_blurring(small, 0xE0, 0x100);
    }
    ege_setalpha(255, small);
    PIMAGE blurred = newimage(width, height);
    ege_drawimage(small, 0, 0, width, height, 0, 0, width / 3, height / 3, blurred);
    delimage(small);
    imagefilter_blurring(blurred, 0xC0, 0x100);
    ege_setalpha(255, blurred);

    // 上方保留原图，下方每个方块共用中心点的颜色。
    const int left = 310, right = 170, band = 100;
    color_t* pixels = getbuffer(photo);
    const color_t* soft = getbuffer(blurred);
    for (int x = 0; x < width; ++x) {
        int top = left - (left - right) * x / width;
        int cx = x / block * block + block / 2;
        for (int y = top; y < height; ++y) {
            int cy = y / block * block + block / 2;
            pixels[y * width + x] = y < top + band ? soft[y * width + x] : soft[cy * width + cx];
        }
    }
    putimage(0, 0, photo);
    delimage(blurred);
    delimage(photo);

    ege_enable_aa(true);
    setcolor(WHITE);
    setlinewidth(6);
    ege_line(0, left, width, right);
    ege_line(0, left + band, width, right + band);
    getch();
    closegraph();
    return 0;
}
