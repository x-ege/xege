# getfillcolor

:::{container} illustrated

读取当前绘图目标或指定图像的填充颜色。在临时换色前保存返回值，画完后可用 [setfillcolor](setfillcolor.md) 把填充颜色改回去。

![先填充蓝色圆，再把填充色换成绿色画另一个圆，两个圆的边框颜色相同](classic-fillcolor.svg)

图中第二次画圆时，当前填充色已变成绿色。用 [getpixel](getpixel.md) 读取左边圆心的像素，得到的仍是蓝色。

:::

## 函数签名

```cpp
color_t getfillcolor(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

当前的填充颜色
