# solidpie

:::{container} illustrated

填充椭圆扇形，不画圆弧和两条半径的轮廓线。先用 [setfillcolor](setfillcolor.md) 选定颜色，再指定圆心、起止角及水平和垂直半径。

![0° 到 180° 的椭圆扇形，pie 只画轮廓，fillpie 和 sector 填充并描边，solidpie 只填充](classic-pie.svg)

图中的上半椭圆从 0° 画到 180°。需要边框时用 [fillpie](fillpie.md)，单独描边时用 [pie](pie.md)。

:::

## 函数签名

```cpp
void solidpie(
    int x, int y, int startAngle, int endAngle, int xRadius, int yRadius,
    PIMAGE pimg = NULL);
void solidpief(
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
