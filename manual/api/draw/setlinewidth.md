# setlinewidth

:::{container} illustrated

设置后续线条的宽度，保留当前线型。图中三条线的起点和终点横坐标相同，从上到下依次把 `width` 设为 1、4 和 12。

![起止横坐标相同的三条水平线，宽度从上到下分别为 1、4、12 像素](classic-width.svg)

若要同时改变虚实样式和线宽，用 [setlinestyle](setlinestyle.md)，并在第三个参数中指定线宽。

:::

## 函数签名

```cpp
void setlinewidth(float width, PIMAGE pimg = NULL);
```

## 参数

- `width` 线形宽度。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

在[七点折线图](polyline.md#示例代码)中，水平参考线宽 3 像素，数据线宽 10 像素。
