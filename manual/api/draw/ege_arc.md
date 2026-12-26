# ege_arc

绘制椭圆弧。线条颜色由 setcolor() 函数 或 setlinecolor() 函数指定

## 函数签名

```cpp
void ege_arc(
    float x,
    float y,
    float w,
    float h,
    float startAngle,
    float sweepAngle,
    PIMAGE pimg = NULL
);
```

## 注意事项

使用的是 ARGB 颜色，透明度不能为 0，否则无绘制效果。

## 参数

- `x` 包围椭圆的矩形的左上角x坐标。
- `y` 包围椭圆的矩形的左上角y坐标。
- `w` 包围椭圆的矩形的宽。
- `h` 包围椭圆的矩形的高。
- `startAngle` 椭圆弧开始的角度（单位为角度，x正方向为0度，y正方向为90度）。
- `sweepAngle` 椭圆弧扫过的角度。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
