# setfillcolor

:::{container} illustrated

设置实心填充色。在带轮廓的图形中，它决定内部颜色，轮廓仍使用线条颜色。

![蓝色轮廓围住浅绿色填充区，深绿色文字位于中央，圆外是白色背景](color-paint.svg)

图中的圆由 [fillcircle](../draw/fillcircle.md) 绘制。保持相同的浅绿色填充，改用 [solidcircle](../draw/solidcircle.md) 就会省去蓝色轮廓。

:::

## 函数签名

```cpp
void setfillcolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 要设置的填充颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
