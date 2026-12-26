# drawbezier

绘制 bezier 曲线，线条颜色由 setcolor() 函数 或 setlinecolor() 函数指定。

## 函数签名

```cpp
void drawbezier(
    int numOfPoints,
    const int *points,
    PIMAGE pimg = NULL
);
```

## 参数

- `numOfPoints` 端点和控制点的总数。绘制 n 段三次贝塞尔曲线需 `3 * n + 1` 个点。末尾不足一段的点会被忽略。
- `points` 每个点的坐标（每连续两个值依次为点的 x 坐标和 y 坐标），数组元素个数为 `numOfPoints * 2`。 每一条 bezier 曲线由两个端点和两个控制点组成，相邻两条则共用端点。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
