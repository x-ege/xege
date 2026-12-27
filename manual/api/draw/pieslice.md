# pieslice

:::{container} illustrated

画带边框的圆扇形。圆弧的两个端点分别连到圆心，围成的区域用 [setfillcolor](setfillcolor.md) 设置的颜色填充。图中从正右方的 0° 逆时针画到正上方的 90°。

![从正右方的 0° 到正上方的 90°，arc 画四分之一圆弧，pieslice 把弧和圆心连成填充扇形](classic-arc.svg)

只画圆弧用 [arc](arc.md)。要分别指定水平半径和垂直半径，用 [sector](sector.md)。

:::

## 函数签名

```cpp
void pieslice(
    int x,
    int y,
    int stangle,
    int endangle,
    int radius,
    PIMAGE pimg = NULL
);
void pieslicef(
    float x,
    float y,
    float stangle,
    float endangle,
    float radius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 圆扇形的圆心 x 坐标。
- `y` 圆扇形的圆心 y 坐标。
- `stangle` 圆扇形的起始角的角度。
- `endangle` 圆扇形的终止角的角度。
- `radius` 圆扇形的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
