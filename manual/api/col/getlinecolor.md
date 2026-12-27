# getlinecolor

:::{container} illustrated

读取目标图像当前的线条颜色。画带轮廓的图形时，这个颜色决定边线的颜色。

![蓝色轮廓围住浅绿色填充区，深绿色文字位于中央，圆外是白色背景](color-paint.svg)

图中 `getlinecolor()` 读出蓝色。圆内的浅绿色由 [getfillcolor](getfillcolor.md) 读取。

:::

## 函数签名

```cpp
color_t getlinecolor(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

窗口（图像）设置的线条颜色
