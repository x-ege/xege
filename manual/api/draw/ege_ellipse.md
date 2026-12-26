# ege_ellipse

绘制椭圆线框，线条颜色由 setcolor() 或 setlinecolor() 函数指定。

## 函数签名

```cpp
void ege_ellipse(
    float x,
    float y,
    float w,
    float h,
    PIMAGE pimg = NULL
);
```

## 参数

- `x, y` 外接矩形左上角的坐标。
- `w, h` 外接矩形的宽和高。
- `pimg` 目标图像，默认为当前绘图目标。

## 返回值

无。

## 注意事项

请设置非零的 Alpha 分量，否则椭圆完全透明。
