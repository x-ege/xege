#include <graphics.h>
#include <cmath>

int main()
{
    initgraph(720, 450, INIT_ANIMATION);
    setbkcolor(BLACK);
    cleardevice();
    ege_enable_aa(true);

    while (is_run() && !kbhit()) {
        // 保留上一帧，让轨迹逐帧变暗、散开。
        imagefilter_blurring(NULL, 192, 248);
        ege_setalpha(255);
        float t = static_cast<float>(fclock() * 2);
        setfillcolor(EGERGB(101, 227, 207));
        ege_fillcircle(360 + 254 * std::cos(t), 225 + 146 * std::sin(2 * t), 16);
        setfillcolor(EGERGB(255, 176, 86));
        ege_fillcircle(360 - 254 * std::cos(t), 225 - 146 * std::sin(2 * t), 16);
        delay_fps(60);
    }
    closegraph();
    return 0;
}
