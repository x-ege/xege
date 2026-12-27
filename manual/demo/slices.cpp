#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(253, 241, 225));
    cleardevice();

    PIMAGE pattern = newimage(480, 300);
    setbkcolor(EGERGB(34, 69, 131), pattern);
    cleardevice(pattern);
    setfillcolor(EGERGB(81, 195, 177), pattern);
    solidcircle(175, 150, 150, pattern);
    setfillcolor(EGERGB(255, 192, 80), pattern);
    solidcircle(264, 150, 118, pattern);
    setfillcolor(EGERGB(239, 92, 72), pattern);
    solidcircle(361, 150, 94, pattern);

    // 每次截取 80 像素宽的竖条，贴到窗口时留出 12 像素间隔。
    PIMAGE strip = newimage();
    int result = grOk;
    for (int i = 0; i < 6; ++i) {
        result = getimage(strip, pattern, i * 80, 0, 80, 300);
        if (result != grOk) break;
        putimage(90 + i * 92, i % 2 ? 95 : 55, strip);
    }
    delimage(strip);
    delimage(pattern);

    if (result == grOk) getch();
    closegraph();
    return result;
}
