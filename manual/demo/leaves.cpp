#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    ege_enable_aa(true);
    setbkcolor(EGERGB(255, 245, 223));
    cleardevice();

    // 两段曲线从叶柄出发，经过叶尖后回到原点。
    ege_path* leaf = ege_path_create();
    if (!leaf) {
        closegraph();
        return 1;
    }
    ege_path_addbezier(leaf, 0, 0, 0, -96, 82, -110, 154, -110);
    ege_path_addbezier(leaf, 154, -110, 154, -36, 100, 0, 0, 0);
    ege_path_close(leaf);

    const color_t greens[] = {EGERGB(121, 190, 122), EGERGB(16, 145, 119), EGERGB(16, 88, 83)};
    ege_transform_translate(360, 176);
    for (int i = 0; i < 3; ++i) {
        setfillcolor(greens[i]);
        ege_fillpath(leaf, 6, 104.0f * i);
        ege_transform_scale(-1, 1);
        ege_fillpath(leaf, 6, 104.0f * i);
        ege_transform_scale(-1, 1);
    }
    ege_transform_reset();
    ege_path_destroy(leaf);
    getch();
    closegraph();
    return 0;
}
