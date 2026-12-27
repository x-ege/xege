#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    ege_enable_aa(true);

    // 先画天空和落日。
    ege_setpattern_lineargradient(0, 0, EGERGB(197, 183, 242),
                                  0, 360, EGERGB(255, 246, 218));
    ege_fillrect(0, 0, 720, 360);
    ege_setpattern_none();
    setfillcolor(EGERGB(255, 184, 53));
    ege_fillcircle(204, 152, 78);

    // 用山脊和画布底边围成多边形，从远到近绘制。
    const ege_point farPeak[] = {
        {0, 282}, {146, 170}, {158, 166}, {170, 170},
        {490, 428}, {490, 450}, {0, 450}
    };
    ege_setpattern_lineargradient(0, 166, EGERGB(252, 241, 255),
                                  0, 370, EGERGB(137, 111, 194));
    ege_fillpoly(7, farPeak);

    const ege_point nearPeak[] = {
        {0, 293}, {66, 345}, {100, 344}, {144, 321}, {439, 105}, {453, 100},
        {467, 105}, {720, 327}, {720, 450}, {0, 450}
    };
    ege_setpattern_lineargradient(0, 100, EGERGB(255, 253, 254),
                                  0, 450, EGERGB(128, 107, 189));
    ege_fillpoly(10, nearPeak);

    // 右侧的背光面与近山共用山顶。
    const ege_point shade[] = {
        {453, 100}, {467, 105}, {720, 327}, {720, 450},
        {284, 450}, {329, 364}, {455, 236}, {476, 186}
    };
    ege_setpattern_lineargradient(0, 100, EGERGB(231, 223, 252),
                                  0, 450, EGERGB(94, 76, 159));
    ege_fillpoly(8, shade);
    ege_setpattern_none();

    getch();
    closegraph();
    return 0;
}
