# solidellipse

:::{container} illustrated

用 [setfillcolor](../col/setfillcolor.md) 指定的颜色填充整个椭圆，不绘制轮廓。`xradius` 控制水平方向的半径，`yradius` 控制竖直方向的半径。

![ellipse 从 0° 画到 360° 得到完整轮廓，fillellipse 填充并描边，solidellipse 只填充](ellipse-styles.svg)

需要轮廓时用 [fillellipse](fillellipse.md)，只画一段弧时用 [ellipse](ellipse.md)。

:::

## 函数签名

```cpp
void solidellipse(int x, int y, int xradius, int yradius,
                  PIMAGE pimg = NULL);
void solidellipsef(float x, float y, float xradius, float yradius,
                   PIMAGE pimg = NULL);
```

## 参数

- `x` 椭圆的圆心 x 坐标。
- `y` 椭圆的圆心 y 坐标。
- `xradius` 椭圆的 x 轴半径。
- `yradius` 椭圆的 y 轴半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
