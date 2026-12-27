# setcolor

:::{container} illustrated

同时设置线条和文字的颜色。填充色和背景色保持原来的设置。

![蓝色轮廓围住浅绿色填充区，深绿色文字位于中央，圆外是白色背景](color-paint.svg)

先用 `setcolor` 将线条和文字都设为蓝色，再用 [settextcolor](settextcolor.md) 单独改成绿色文字，就能得到图中的配色。

:::

## 函数签名

```cpp
void setcolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 要设置的前景颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
