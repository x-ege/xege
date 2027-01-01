# ege_point 结构体

:::{container} illustrated

用两个浮点数保存一个点的位置。横坐标为 `x`，纵坐标为 `y`。

![横轴向右，纵轴向下。线段由左上方的起点连向右下方的终点。](vector-segment.svg)

图中两端各用一个 [ege_point](ege_point.md) 表示。对多个点按顺序连线，可以使用 [ege_drawpoly](ege_drawpoly.md)。

:::

## 类型定义

```cpp
struct ege_point {
    float x;
    float y;
};
```

## 成员

- `x`、`y` 点的横坐标和纵坐标。
