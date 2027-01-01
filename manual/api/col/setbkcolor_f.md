# setbkcolor_f

:::{container} illustrated

设置清屏时使用的背景色，保留图像中已有的像素。

![先设置蓝色清屏背景，白底和绿圆仍保留，清屏后画面变为纯蓝](color-clear.svg)

在白底绿圆上调用 `setbkcolor_f(EGERGB(26, 115, 232))`，画面暂时不变。再调用 [cleardevice](../env/cleardevice.md)，整张图像就会填成蓝色。

:::

## 函数签名

```cpp
void setbkcolor_f(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 指定要设置的背景颜色。注意，该设置会同时影响文字背景色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
