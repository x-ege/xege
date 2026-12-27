# setlinecolor

:::{container} illustrated

设置绘图时的线条颜色，不改变当前的文字颜色或填充色。

![蓝色轮廓围住浅绿色填充区，深绿色文字位于中央，圆外是白色背景](color-paint.svg)

例如，先把线条设成蓝色，再用 [fillcircle](../draw/fillcircle.md) 画带轮廓的圆。蓝色只用在圆周，内部使用 [setfillcolor](setfillcolor.md) 指定的颜色。

:::

## 函数签名

```cpp
void setlinecolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 线条颜色
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
