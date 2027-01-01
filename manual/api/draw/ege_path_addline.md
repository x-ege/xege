# ege_path_addline

:::{container} illustrated

往路径当前图形单元中添加一条直线。

![横轴向右，纵轴向下。线段由左上方的起点连向右下方的终点。](vector-segment.svg)

两组坐标依次指定线段起点和终点。将线段加入路径后，用 [ege_drawpath](ege_drawpath.md) 显示线条。

:::

## 说明

如果路径中的当前图形单元没有闭合，会自动在当前图形单元的末尾点与新添加
图形的起始点之间用一条直线连接。
如果不希望自动连接，可以在添加前调用 [ege_path_start](ege_path_start.md) 开始新的图形单元

## 函数签名

```cpp
void ege_path_addline(
    ege_path* path,        // 路径
    float x1,              // 起点 x 坐标
    float y1,              // 起点 y 坐标
    float x2,              // 终点 x 坐标
    float y2               // 终点 y 坐标
);
```

## 参数

- `path` 路径
- `x1, y1` 直线起点坐标
- `x2, y2` 直线终点坐标

## 返回值

无。
