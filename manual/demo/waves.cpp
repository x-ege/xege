#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    ege_enable_aa(true);
    setbkcolor(EGERGB(230, 248, 244));
    cleardevice();

    const color_t colors[] = {EGERGB(0, 151, 142), EGERGB(21, 106, 191), EGERGB(22, 55, 104)};
    setlinecap(LINECAP_ROUND);
    setlinejoin(LINEJOIN_ROUND);
    setlinewidth(18);
    for (int i = 0; i < 3; ++i) {
        float y = 165.0f + i * 60;
        // 两段曲线共用中间的端点，控制点关于它对称。
        const ege_point wave[] = {{84, y}, {176, y - 172}, {268, y + 172}, {360, y},
                                  {452, y - 172}, {544, y + 172}, {636, y}};
        setcolor(colors[i]);
        ege_bezier(7, wave);
    }

    getch();
    closegraph();
    return 0;
}
