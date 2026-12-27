# moverel

:::{container} illustrated

从当前点出发，水平移动 `dx`、垂直移动 `dy`，沿途不画线。从 `(20, 10)` 调用 `moverel(60, 30)`，当前点就变为 `(80, 40)`。

![由 (20, 10) 向右移动 60、向下移动 30 到达 (80, 40)，起止点之间不画线](classic-move.svg)

已知目标坐标时可以直接用 [moveto](moveto.md)。要沿同样的偏移画线，用 [linerel](linerel.md)。

:::

## 函数签名

```cpp
void moverel(
    int dx,
    int dy,
    PIMAGE pimg = NULL
);
```

## 参数

- `dx` 将当前点沿 x 轴移动 dx。
- `dy` 将当前点沿 y 轴移动 dy。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
