# putpixel

:::{container} illustrated

把给定的颜色直接写到 `(x, y)` 处的一个像素。图中的蓝点在第 3 列、第 2 行，坐标从 0 开始计数，写入时传入 `(2, 1)`。

![像素网格从左上角开始编号，坐标 (2, 1) 为蓝色，(4, 3) 为绿色](classic-pixels.svg)

用 [getpixel](getpixel.md) 读回该点颜色。要把前景色与原像素混合，可用 [putpixel_alphablend](putpixel_alphablend.md)。

:::

## 函数签名

```cpp
void putpixel(
    int x,
    int y,
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 点的 x 坐标。
- `y` 点的 y 坐标。
- `color` 点的颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 其它说明

另有高速版的putpixel_f函数，参数一样，作用一样，但不进行相对坐标变换和边界检查
（如果越界绘图，要么画错地方，要么程序结果莫名其妙，甚至直接崩溃）
并且必须在窗口锁定绘图模式下才能使用，否则将发生不可预知的结果。
