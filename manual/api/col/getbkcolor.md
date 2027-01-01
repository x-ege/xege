# getbkcolor

:::{container} illustrated

读取目标图像设置的背景色。它决定下一次 [cleardevice](../env/cleardevice.md) 用什么颜色清屏。

![先设置蓝色清屏背景，白底和绿圆仍保留，清屏后画面变为纯蓝](color-clear.svg)

图中调用 [setbkcolor_f](setbkcolor_f.md) 后，`getbkcolor()` 已返回蓝色，原来的白底和绿圆还在。要读取画面中某个点的颜色，用 [getpixel](getpixel.md)。

:::

## 函数签名

```cpp
color_t getbkcolor(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

窗口(图像)的背景颜色。
