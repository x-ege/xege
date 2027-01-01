# fillpie

:::{container} illustrated

按水平半径、垂直半径和起止角画椭圆扇形，填充内部并描边。用 [setfillcolor](setfillcolor.md) 设置填充颜色，用 [setlinecolor](../col/setlinecolor.md) 设置边框颜色。

![0° 到 180° 的椭圆扇形，pie 只画轮廓，fillpie 和 sector 填充并描边，solidpie 只填充](classic-pie.svg)

图中起止角为 0° 和 180°。只画轮廓用 [pie](pie.md)，只填充内部用 [solidpie](solidpie.md)。

:::

## 函数签名

```cpp
void fillpie(
    int x, int y, int startAngle, int endAngle, int xRadius, int yRadius,
    PIMAGE pimg = NULL);
void fillpief(
    float x, float y, float startAngle, float endAngle, float xRadius, float yRadius,
    PIMAGE pimg = NULL);
```

## 参数

- `x` 饼形的圆心 x 坐标。
- `y` 饼形的圆心 y 坐标。
- `startAngle` 饼形的起始角的角度。
- `endAngle` 饼形的终止角的角度。
- `xRadius` 饼形的水平半径。
- `yRadius` 饼形的垂直半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
