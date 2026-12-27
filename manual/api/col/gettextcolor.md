# gettextcolor

:::{container} illustrated

读取当前设置的文字颜色。改变线条颜色不会影响这个值。

![蓝色轮廓围住浅绿色填充区，深绿色文字位于中央，圆外是白色背景](color-paint.svg)

图中 `gettextcolor()` 读出文字的深绿色。要读取蓝色轮廓的颜色，调用 [getlinecolor](getlinecolor.md)。

:::

## 函数签名

```cpp
color_t gettextcolor(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

窗口（图像）的文本颜色
