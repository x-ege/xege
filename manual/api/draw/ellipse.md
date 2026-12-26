# ellipse

绘制椭圆弧线。
线条颜色由 setcolor() 函数 或 setlinecolor() 函数指定。

## 函数签名

```cpp
void ellipse(
    int x,
    int y,
    int stangle,
    int endangle,
    int xradius,
    int yradius,
    PIMAGE pimg = NULL
);
void ellipsef(
    float x,
    float y,
    float stangle,
    float endangle,
    float xradius,
    float yradius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 椭圆弧线的圆心 x 坐标。
- `y` 椭圆弧线的圆心 y 坐标。
- `stangle` 椭圆弧线的起始角的角度。
- `endangle` 椭圆弧线的终止角的角度。
- `xradius` 椭圆弧线的 x 轴半径。
- `yradius` 椭圆弧线的 y 轴半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
