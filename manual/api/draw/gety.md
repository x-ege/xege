# gety

:::{container} illustrated

读取当前绘图点的纵坐标。调用 `moveto(80, 40)` 后，`gety()` 返回 `40`。图中纵轴向下，蓝点位于横轴下方 40 像素处。

![当前点为 (80, 40)，向上投影到横轴读到 80，向左投影到纵轴读到 40](classic-point.svg)

配合 [getx](getx.md) 可读出完整坐标。调用 [lineto](lineto.md) 后，当前点随之移到线段终点。

:::

## 函数签名

```cpp
int gety(
    PCIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

当前 y 坐标。
