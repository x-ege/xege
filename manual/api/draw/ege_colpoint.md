# ege_colpoint 结构体

保存一个顶点的坐标和颜色，用于 [fillpoly_gradient](fillpoly_gradient.md) 的渐变填充。

## 类型定义

```cpp
struct ege_colpoint {
    float x;
    float y;
    color_t color;
};
```

## 成员

- `x`、`y` 顶点坐标。
- `color` 顶点的颜色。
