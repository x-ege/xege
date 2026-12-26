# ege_fillpoly

绘制无边框的填充多边形。填充颜色由 setfillcolor() 函数指定

## 函数签名

```cpp
void ege_fillpoly(
    int numpoints,
    const ege_point* polypoints,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `numpoints` 多边形顶点个数。
- `polypoints` 每个顶点的坐标，数组元素个数为 numpoints，首尾两个点自动相连。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
