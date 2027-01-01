# getfillcolor

:::{container} illustrated

读取目标图像当前的填充色。它与线条颜色可以分别设置。

![蓝色轮廓围住浅绿色填充区，深绿色文字位于中央，圆外是白色背景](color-paint.svg)

图中 `getfillcolor()` 读出圆内的浅绿色。若要读取圆周使用的蓝色，调用 [getlinecolor](getlinecolor.md)。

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

窗口（图像）的填充颜色
