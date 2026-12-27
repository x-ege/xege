#include <graphics.h>

int main()
{
    initgraph(720, 450, INIT_DEFAULT);
    setbkcolor(EGERGB(220, 242, 255));
    cleardevice();

    const int tail[] = {394, 290, 345, 333, 263, 323, 210, 374, 132, 367};
    const int left[] = {362, 60, 249, 172, 394, 290};
    const int right[] = {362, 60, 473, 138, 394, 290};
    const int rim[] = {362, 60, 473, 138, 394, 290, 249, 172};
    setlinewidth(5);
    setcolor(EGERGB(26, 65, 107));
    polyline(5, tail);
    setfillcolor(EGERGB(255, 190, 70));
    solidpoly(3, left);
    setfillcolor(EGERGB(250, 106, 78));
    solidpoly(3, right);
    polygon(4, rim);
    line(362, 60, 394, 290);
    line(249, 172, 473, 138);

    getch();
    closegraph();
    return 0;
}
