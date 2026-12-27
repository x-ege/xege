# putpixels

:::{container} illustrated

一次写入多个像素。数组中每三个整数依次表示一个点的 `x`、`y` 和颜色。图中两点需要六个整数，传给 `numOfPoints` 的值为 `2`。

![像素网格从左上角开始编号，坐标 (2, 1) 为蓝色，(4, 3) 为绿色](classic-pixels.svg)

先写入蓝点 `(2, 1)` 的坐标和颜色，再写入绿点 `(4, 3)` 的坐标和颜色。只画一个点时可直接用 [putpixel](putpixel.md)。

:::

## 函数签名

```cpp
void putpixels(int numOfPoints, const int* points, PIMAGE pimg = NULL);
```

## 参数

- `numOfPoints` 点的数目。
- `points` 指向 `int` 数组，每三个元素依次表示一个点的 x 坐标、y 坐标和颜色值。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 其它说明

另有高速版的putpixels_f函数，参数一样，作用一样，但不进行相对坐标变换和边界检查
（如果越界绘图，要么画错地方，要么程序结果莫名其妙，甚至直接崩溃）
并且必须在窗口锁定绘图模式下才能使用，否则将发生不可预知的结果。
