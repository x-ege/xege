# polygon

连接各顶点并自动闭合，绘制多边形轮廓，内部不填充。对照 [polyline](polyline.md) 查看区别。

## 函数签名

```cpp
void polygon(int numOfPoints, const int* points, PIMAGE pimg = NULL);
```

## 参数

- `numOfPoints` 顶点个数。
- `points` 坐标数组，按 `x0, y0, x1, y1, ...` 排列，共 `2 * numOfPoints` 个整数。
- `pimg` 目标图像，默认使用当前绘图目标。

## 返回值

无。

## 示例代码

```cpp
#include <graphics.h>

int main()
{
    initgraph(320, 200, INIT_DEFAULT);
    const int points[] = {40, 160, 160, 40, 280, 160};
    polygon(3, points);
    getch();
    closegraph();
    return 0;
}
```
