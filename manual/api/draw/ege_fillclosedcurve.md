# ege_fillclosedcurve

绘制填充的闭合基数样条曲线。填充颜色由 setfillcolor() 指定

## 函数签名

```cpp
void ege_fillclosedcurve(int numOfPoints, const ege_point* points, PIMAGE pimg = NULL);
void ege_fillclosedcurve(
    int numOfPoints, const ege_point* points, float tension, PIMAGE pimg = NULL);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `numOfPoints` 点的个数。
- `points` 每个点的坐标，数组元素个数为 numOfPoints。 基数样条曲线经过所有点。
- `tension` 曲线张力，为 0.0 时闭合曲线变为多边形。（默认设置为 0.25）
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
