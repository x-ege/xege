# getcolor

:::{container} illustrated

读取当前前景色。这个函数与 [getlinecolor](getlinecolor.md) 返回同一个线条颜色值。

![蓝色轮廓围住浅绿色填充区，深绿色文字位于中央，圆外是白色背景](color-paint.svg)

图中轮廓是蓝色，文字是绿色。此时 `getcolor()` 读出蓝色，读取文字颜色要用 [gettextcolor](gettextcolor.md)。

:::

## 函数签名

```cpp
color_t getcolor(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

窗口（图像）的前景色。
