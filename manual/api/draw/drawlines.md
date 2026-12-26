# drawlines

绘制多条线段，线条颜色由 setcolor() 函数 或 setlinecolor() 函数指定。

## 函数签名

```cpp
void drawlines(
    int numOfLines,
    const int *points,
    PIMAGE pimg = NULL
);
```

## 参数

- `numOfLines` 线段数目。
- `points` 每个点的坐标（每连续两个值依次为点的 x 坐标和 y 坐标）, 数组元素个数为 `numOfLines * 4`。 每两个点画一线段。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
