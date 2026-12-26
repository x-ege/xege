# ege_line

绘制直线， 线条颜色由 setcolor() 函数 或 setlinecolor() 函数指定。

## 函数签名

```cpp
void ege_line(
    float x1,
    float y1,
    float x2,
    float y2,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `x1` 线的起始点的 x 坐标。
- `y1` 线的起始点的 y 坐标。
- `x2` 线的终止点的 x 坐标（该点本身画不到）。
- `y2` 线的终止点的 y 坐标（该点本身画不到）。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
