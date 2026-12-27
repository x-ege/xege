# ege_setpattern_lineargradient

:::{container} illustrated

将高级绘图的填充模式设为线性渐变。渐变带的宽度由指定的两点决定。

![从蓝色起点到绿色终点，颜色沿两点连线的方向渐变。](vector-linear.svg)

两个端点确定渐变方向。图中两点的纵坐标相同，颜色从左到右由 `c1` 过渡到 `c2`。填充区域应位于有效的渐变带内。

:::

## 函数签名

```cpp
void ege_setpattern_lineargradient(
    float x1,
    float y1,
    color_t c1,
    float x2,
    float y2,
    color_t c2,
    PIMAGE pimg = NULL
);
```

## 参数

- `x1, y1, c1` 第一个点的坐标及颜色
- `x2, y2, c2` 第二个点的坐标及颜色
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/dusk.webp" alt="蓝紫色的天空向下渐变为淡橙色，圆月和三颗星悬在山丘上方">

**暮色山丘**
把渐变终点从 `(0, 350)` 改为 `(720, 0)`，天空的颜色就会从左向右过渡。画完天空后用 [ege_setpattern_none](ege_setpattern_none.md) 关闭渐变，月亮和山丘仍用纯色。

:::

[下载 dusk.cpp](../../demo/dusk.cpp)

```{literalinclude} ../../demo/dusk.cpp
:language: cpp
```
