#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    ege_enable_aa(true);

    ege_setpattern_lineargradient(0, 0, EGERGB(49, 69, 145),
                                  0, 350, EGERGB(255, 177, 134));
    ege_fillrect(0, 0, 720, 350);
    ege_setpattern_none();

    setfillcolor(EGERGB(255, 241, 198));
    ege_fillcircle(232, 138, 66);
    ege_fillcircle(461, 89, 4);
    ege_fillcircle(538, 176, 3);
    ege_fillcircle(596, 132, 5);
    setfillcolor(EGERGB(55, 74, 132));
    ege_fillellipse(-240, 242, 940, 500);
    setfillcolor(EGERGB(28, 48, 95));
    ege_fillellipse(95, 284, 1060, 486);

    getch();
    closegraph();
    return 0;
}
