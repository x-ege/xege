# ege_path_addcircle

:::{container} illustrated

往路径中添加一个圆。

![左侧以 (x, y) 为圆心，半径为 r。右侧是相同大小的填充圆。](vector-circle.svg)

圆心和半径确定圆的位置和大小。用 [ege_drawpath](ege_drawpath.md) 画圆周，或用 [ege_fillpath](ege_fillpath.md) 填充内部。

:::

## 说明

添加的图形为闭合图形，相当于开始一个新的图形单元然后添加图形并将其闭合。
不会自动与上一个图形单元进行连接，也不会闭合上一个图形单元。

## 函数签名

```cpp
void ege_path_addcircle(
    ege_path* path,        // 路径
    float x,               // 圆心 x 坐标
    float y,               // 圆心 y 坐标
    float radius           // 圆的半径
);
```

## 参数

- `path` 路径
- `x, y` 圆心坐标
- `radius` 圆的半径

## 返回值

无。
