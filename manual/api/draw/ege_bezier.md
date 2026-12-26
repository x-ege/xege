# ege_bezier

绘制 bezier 曲线，线条颜色由 setcolor() 函数 或 setlinecolor() 函数指定。

## 函数签名

```cpp
void ege_bezier(int numOfPoints, const ege_point* points, PIMAGE pimg = NULL);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `numOfPoints` 控制多边形点的个数，数值需要是 3n+1 ，如果不是，则忽略最后面若干个点。
- `points` 每个点的坐标，数组元素个数为 numOfPoints。 每一条 bezier 曲线由两个端点和两个控制点组成，相邻两条则共用端点。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
