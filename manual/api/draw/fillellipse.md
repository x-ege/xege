# fillellipse

:::{container} illustrated

绘制带轮廓的完整椭圆。用 [setfillcolor](../col/setfillcolor.md) 设置填充颜色，用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置轮廓颜色。

![ellipse 从 0° 画到 360° 得到完整轮廓，fillellipse 填充并描边，solidellipse 只填充](ellipse-styles.svg)

水平半径和竖直半径相等时，效果与 [fillcircle](fillcircle.md) 相同。

:::

## 函数签名

```cpp
void fillellipse(int x, int y, int xradius, int yradius,
                 PIMAGE pimg = NULL);
void fillellipsef(float x, float y, float xradius, float yradius,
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
