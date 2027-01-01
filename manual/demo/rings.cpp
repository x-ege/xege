#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    ege_enable_aa(true);
    setbkcolor(EGERGB(237, 245, 255));
    cleardevice();

    const color_t colors[] = {EGERGB(33, 98, 214), EGERGB(0, 137, 120), EGERGB(245, 111, 62)};
    const float progress[] = {0.84f, 0.62f, 0.38f};
    setlinewidth(32);
    setlinecap(LINECAP_ROUND);
    setlinejoin(LINEJOIN_ROUND);
    for (int i = 0; i < 3; ++i) {
        float r = 160.0f - 46 * i;
        setcolor(EGERGB(215, 228, 244));
        ege_circle(360, 225, r);
        setcolor(colors[i]);
        ege_arc(360 - r, 225 - r, 2 * r, 2 * r, -90, 360 * progress[i]);
    }

    getch();
    closegraph();
    return 0;
}
