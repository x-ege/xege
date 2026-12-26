# ege_drawpoly

画多边形线框，线条颜色由 setcolor() 或 setlinecolor() 函数指定。

## 函数签名

```cpp
void ege_drawpoly(
    int numpoints,
    const ege_point* polypoints,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `numpoints` 多边形点的个数。
- `polypoints` 每个点的坐标，数组元素个数为 numpoints。 该函数并不会自动连接多边形首尾。如果需要画封闭的多边形，请将最后一个点设置为与第一点相同。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
