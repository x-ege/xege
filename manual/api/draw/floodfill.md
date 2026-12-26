# floodfill

这个函数使用 setfillstyle() 设置的填充方式对区域进行填充。
填充颜色由 setfillcolor() 函数指定。

## 函数签名

```cpp
void floodfill(
    int x,
    int y,
    int border,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 填充的起始点 x 坐标。
- `y` 填充的起始点 y 坐标。
- `border` 填充的边界颜色。填充动作在该颜色围成的区域内填充。如果该颜色围成的区域不封闭，那么将使全屏幕都填充上。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
