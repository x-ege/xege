# ege_rect 结构体

:::{container} illustrated

用 `x`、`y`、`w` 和 `h` 四个浮点数保存矩形的位置和尺寸。

![矩形左上角为 (x, y)，向右延伸 w，向下延伸 h，右下边界为 (x + w, y + h)。](vector-box.svg)

前两个坐标给出左上角的位置。宽、高决定矩形向右和向下延伸的距离，右下边界用左上角坐标加上宽、高求得。

:::

## 类型定义

```cpp
struct ege_rect {
    float x;
    float y;
    float w;
    float h;
};
```

## 成员

- `x`、`y` 矩形左上角坐标。
- `w`、`h` 矩形的宽度和高度。
