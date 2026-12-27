# ege_fillrect

:::{container} illustrated

填充矩形，不绘制边框。用 [setfillcolor](../col/setfillcolor.md) 设置填充颜色。

![矩形左上角为 (x, y)，向右延伸 w，向下延伸 h，右下边界为 (x + w, y + h)。](vector-box.svg)

前两个坐标给出左上角的位置。宽、高决定矩形向右和向下延伸的距离，右下边界用左上角坐标加上宽、高求得。

:::

## 函数签名

```cpp
void ege_fillrect(
    float x,
    float y,
    float w,
    float h,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `x` 矩形左上角 x 坐标。
- `y` 矩形左上角 y 坐标。
- `w` 矩形宽。
- `h` 矩形高。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
