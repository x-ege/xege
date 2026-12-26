# solidpoly

绘制无边框填充多边形。填充颜色由 setfillcolor() 函数指定。

## 函数签名

```cpp
void solidpoly(
    int numOfPoints,
    const int *points,
    PIMAGE pimg = NULL
);
```

## 参数

- `numOfPoints` 多边形点的个数。
- `points` 每个点的坐标，数组元素个数为 `numOfPoints * 2`。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
