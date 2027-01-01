#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    // 0 是底色，1 是叶子，2 是果肉，3 是种子。
    const color_t palette[] = {
        EGERGB(255, 238, 221), EGERGB(15, 126, 92),
        EGERGB(239, 71, 81), EGERGB(255, 216, 111)
    };
    const char* rows[] = {
        "000001000", "010011010", "001111100",
        "022111220", "222212222", "232232232",
        "222222222", "022323220", "022222220",
        "002232200", "000222000", "000020000"
    };

    PIMAGE berry = newimage(9, 12);
    for (int y = 0; y < 12; ++y) {
        for (int x = 0; x < 9; ++x) {
            int index = rows[y][x] - '0';
            putpixel(x, y, palette[index], berry);
        }
    }
    setbkcolor(palette[0]);
    cleardevice();
    putimage(225, 45, 270, 360, berry, 0, 0, 9, 12);
    delimage(berry);

    getch();
    closegraph();
    return 0;
}
