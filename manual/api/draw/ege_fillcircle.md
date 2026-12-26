# ege_fillcircle

绘制无边框的填充圆。填充颜色由 setfillcolor() 函数指定。

## 函数签名

```cpp
void ege_fillcircle(
    float x,
    float y,
    float radius,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则可能无绘制效果。

## 参数

- `x` 圆的圆心 x 坐标。
- `y` 圆的圆心 y 坐标。
- `radius` 圆的半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
