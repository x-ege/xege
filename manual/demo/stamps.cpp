#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    const color_t key = EGERGB(30, 55, 109);
    setbkcolor(key);
    cleardevice();
    setfillcolor(EGERGB(255, 189, 83));
    solidcircle(88, 88, 64);

    // 把画布左上角保存下来，再换成带横条的背景。
    PIMAGE stamp = newimage();
    if (getimage(stamp, 0, 0, 176, 176) != grOk) {
        delimage(stamp);
        closegraph();
        return 1;
    }
    setbkcolor(EGERGB(217, 243, 243));
    cleardevice();
    setfillcolor(EGERGB(0, 144, 138));
    solidrect(0, 201, 720, 249);

    putimage(56, 137, stamp);
    putimage_transparent(NULL, stamp, 272, 137, key);
    putimage_alphatransparent(NULL, stamp, 488, 137, key, 128);
    delimage(stamp);

    getch();
    closegraph();
    return 0;
}
