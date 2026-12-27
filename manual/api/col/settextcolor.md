# settextcolor

:::{container} illustrated

单独设置文字颜色，保留当前的线条颜色和填充色。

![蓝色轮廓围住浅绿色填充区，深绿色文字位于中央，圆外是白色背景](color-paint.svg)

在浅绿色的圆内写字时，先用 `settextcolor` 指定深绿色，再用 [setbkmode](setbkmode.md) 选择 `TRANSPARENT`，让字间露出圆的底色。

:::

## 函数签名

```cpp
void settextcolor(
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `color` 文本颜色
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
