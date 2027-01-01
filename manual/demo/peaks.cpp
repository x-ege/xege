#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    ege_enable_aa(true);
    setbkcolor(EGERGB(255, 237, 208));
    cleardevice();

    setfillcolor(EGERGB(255, 125, 76));
    ege_fillcircle(458, 174, 96);

    // 山脚的两个顶点落在画布底边，先画远山。
    const ege_point distant[] = {
        {0, 310}, {178, 148}, {266, 220}, {352, 126}, {720, 380}, {720, 450}, {0, 450}
    };
    const ege_point foreground[] = {
        {0, 244}, {234, 353}, {602, 172}, {720, 235}, {720, 450}, {0, 450}
    };
    setfillcolor(EGERGB(91, 146, 184));
    ege_fillpoly(7, distant);
    setfillcolor(EGERGB(23, 73, 100));
    ege_fillpoly(6, foreground);

    getch();
    closegraph();
    return 0;
}
