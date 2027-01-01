# getpixel

:::{container} illustrated

按当前视口内的坐标读取一个像素的 ARGB 颜色。横坐标向右递增，纵坐标向下递增。

![放大的四列三行像素中，第 3 列第 2 行的蓝色像素坐标为 (2, 1)，颜色值为 0xFF1A73E8](color-pixel.svg)

坐标从 0 开始。图中 `getpixel(2, 1)` 返回 `0xFF1A73E8`。用 [EGEGET_B](EGEGET_B.md) 提取这个像素的蓝色分量，结果为 232。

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

- `x` 像素点的 x 坐标
- `y` 像素点的 y 坐标
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

指定像素点的 ARGB 颜色。

## 其它说明

另有高速版的getpixel_f函数，参数一样，作用一样，但不进行相对坐标变换和边界检查（如果越界绘图，要么画错地方，要么程序结果莫名其妙，甚至直接崩溃），并且必须在批量绘图模式下才能使用，否则将发生不可预知的结果。
