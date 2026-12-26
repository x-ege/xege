# drawpoly

绘制多边形，线条颜色由 setcolor() 函数或 setlinecolor() 函数指定

## 函数签名

```cpp
void drawpoly(
    int numOfPoints,
    const int *points,
    PIMAGE pimg = NULL
);
```

## 参数

- `numOfPoints` 多边形点的个数。
- `points` 每个点的坐标（依次两个分别为x,y），数组元素个数为 `numOfPoints * 2`。 该函数并不会自动连接多边形首尾。如果需要画封闭的多边形，请将最后一个点设置为与第一点相同。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
