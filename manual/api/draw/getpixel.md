# getpixel

:::{container} illustrated

读取视口内 `(x, y)` 处像素的 ARGB 颜色。图中从左上角的 `(0, 0)` 开始计数，`getpixel(2, 1)` 读出蓝色，`getpixel(4, 3)` 读出绿色。

![像素网格从左上角开始编号，坐标 (2, 1) 为蓝色，(4, 3) 为绿色](classic-pixels.svg)

写入单个像素用 [putpixel](putpixel.md)。一次写入多个点用 [putpixels](putpixels.md)。

:::

## 函数签名

```cpp
color_t getpixel(
    int x,
    int y,
    PCIMAGE pimg = NULL
);
```

## 参数

- `x` 要获取颜色的 x 坐标。
- `y` 要获取颜色的 y 坐标。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

指定点的颜色。

## 其它说明

另有高速版的getpixel_f函数，参数一样，作用一样，但不进行相对坐标变换和边界检查（如果越界绘图，要么画错地方，要么程序结果莫名其妙，甚至直接崩溃），并且必须在批量绘图模式下才能使用，否则将发生不可预知的结果。
