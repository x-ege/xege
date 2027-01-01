#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_ANIMATION);
    setbkcolor(EGERGB(211, 237, 255));
    ege_enable_aa(true);

    // 在透明图像上画四片风叶，旋转时只需贴这一张图。
    PIMAGE sails = newimage(320, 320);
    setbkcolor(0, sails);
    cleardevice(sails);
    ege_transform_translate(160, 160, sails);
    const ege_point blade[] = {{0, 0}, {0, -146}, {64, -96}};
    for (int i = 0; i < 4; ++i) {
        setfillcolor(i % 2 ? EGERGB(244, 99, 66) : EGERGB(255, 174, 49), sails);
        ege_fillpoly(3, blade, sails);
        ege_transform_rotate(90, sails);
    }

    while (is_run() && !kbhit()) {
        cleardevice();
        setfillcolor(EGERGB(27, 77, 113));
        ege_fillrect(354, 190, 12, 260);
        float angle = static_cast<float>(fclock());
        putimage_rotatezoom(NULL, sails, 360, 190, 0.5f, 0.5f, angle, 1, true, 255, true);
        ege_fillcircle(360, 190, 16);
        delay_fps(60);
    }

    delimage(sails);
    closegraph();
    return 0;
}
