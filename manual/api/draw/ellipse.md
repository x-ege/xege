# ellipse

:::{container} illustrated

以 `(x, y)` 为中心绘制椭圆弧。角度从椭圆最右端开始，逆时针增加。例如，起始角为 0°、终止角为 90° 时，画出右上方的四分之一段弧。

![以 (x, y) 为中心，从右端的 0° 逆时针画到顶端的 90°，水平和竖直半径分别为 xradius 和 yradius](ellipse-angles.svg)

用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置弧线颜色。图中的虚线仅用于标出椭圆的其余部分。

:::

## 函数签名

```cpp
void ellipse(int x, int y, int stangle, int endangle,
             int xradius, int yradius, PIMAGE pimg = NULL);
void ellipsef(float x, float y, float stangle, float endangle,
              float xradius, float yradius, PIMAGE pimg = NULL);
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
