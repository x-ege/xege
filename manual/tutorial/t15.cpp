#include <graphics.h>

int main()
{
    initgraph(640, 480, INIT_ANIMATION);
    setbkcolor(EGERGB(235, 247, 243));
    setbkmode(TRANSPARENT);
    setfont(22, 0, "Consolas");

    mouse_msg msg = {};
    while (is_run() && !kbhit()) {
        // 读完队列，只显示最近一条消息。
        while (mousemsg()) {
            msg = getmouse();
        }

        cleardevice();
        setcolor(EGERGB(106, 172, 163));
        line(0, msg.y, 639, msg.y);
        line(msg.x, 0, msg.x, 479);
        setfillcolor(msg.is_down() ? EGERGB(247, 112, 72) : EGERGB(13, 121, 105));
        solidcircle(msg.x, msg.y, 14);

        settextcolor(EGERGB(21, 61, 73));
        xyprintf(32, 28, "x = %d    y = %d", msg.x, msg.y);
        xyprintf(32, 356, "move %d    down %d    up %d",
                 msg.is_move(), msg.is_down(), msg.is_up());
        xyprintf(32, 390, "left %d    middle %d    right %d",
                 msg.is_left(), msg.is_mid(), msg.is_right());
        xyprintf(32, 424, "wheel %d    wheel rotate %d", msg.is_wheel(), msg.wheel);
        delay_fps(60);
    }
    closegraph();
    return 0;
}
