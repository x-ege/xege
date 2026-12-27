#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_ANIMATION);
    ege_enable_aa(true);
    setbkcolor(EGERGB(22, 49, 86));

    while (is_run() && !kbhit()) {
        cleardevice();
        ege_transform_translate(360, 225);
        ege_transform_rotate(static_cast<float>(fclock() * 15));

        // 每画一片花瓣，局部坐标系就转过一格。
        setfillcolor(EGERGB(122, 226, 211));
        for (int i = 0; i < 12; ++i) {
            ege_fillroundrect(-23, -170, 46, 112, 23);
            ege_transform_rotate(30);
        }
        ege_transform_reset();
        setfillcolor(EGERGB(255, 205, 97));
        ege_fillcircle(360, 225, 48);
        delay_fps(60);
    }
    closegraph();
    return 0;
}
