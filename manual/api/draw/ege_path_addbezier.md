# ege_path_addbezier

:::{container} illustrated

向路径的当前图形单元添加一段或多段三次贝塞尔曲线。

![端点 P0、P3 位于曲线上，控制点 P1、P2 决定曲线在两端的方向。](bezier-points.svg)

每一段需要两个端点和两个控制点。下一段沿用上一段的终点，只需再给出三个点。

:::

## 说明

如果路径中的当前图形单元没有闭合，会自动在当前图形单元的末尾点与新添加
图形的起始点之间用一条直线连接。
如果不希望自动连接，可以在添加前调用 [ege_path_start](ege_path_start.md) 开始新的图形单元

## 函数签名

```cpp
void ege_path_addbezier(ege_path* path, int numOfPoints, const ege_point* points);
void ege_path_addbezier(
    ege_path* path, float x1, float y1, float x2, float y2, float x3, float y3,
    float x4, float y4);
```

## 参数

- `path` 路径
- `x1, y1` 到 `x4, y4` 依次指定起点、两个控制点和终点。
- `numOfPoints` 点数。绘制 `n` 段曲线需要 `3 * n + 1` 个点，至少 4 个。
- `points` 依次存放端点和控制点的坐标数组。

## 返回值

无。

## 示例代码

[镜像叶片](ege_fillpath.md#示例代码)让第一段曲线从叶柄到达叶尖，第二段从叶尖回到叶柄。
