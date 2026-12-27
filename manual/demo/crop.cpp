#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(255, 245, 221));
    cleardevice();

    PIMAGE fruit = newimage(256, 256);
    setbkcolor(EGERGB(204, 235, 213), fruit);
    cleardevice(fruit);
    ege_enable_aa(true, fruit);
    setfillcolor(EGERGB(255, 142, 44), fruit);
    ege_fillcircle(119, 145, 82, fruit);
    setfillcolor(EGERGB(18, 113, 83), fruit);
    ege_fillellipse(116, 32, 78, 34, fruit);
    setfillcolor(EGERGB(255, 212, 118), fruit);
    ege_fillcircle(148, 109, 14, fruit);

    // 左边画原图，右边把框中的 128 × 128 像素放大两倍。
    ege_drawimage(fruit, 80, 97);
    setcolor(EGERGB(23, 68, 88));
    setlinewidth(3);
    rectangle(80 + 96, 97 + 16, 80 + 224, 97 + 144);
    ege_drawimage(fruit, 384, 97, 256, 256, 96, 16, 128, 128);
    delimage(fruit);

    getch();
    closegraph();
    return 0;
}
