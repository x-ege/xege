# sector

:::{container} illustrated

画带边框的填充椭圆扇形，效果与 [fillpie](fillpie.md) 相同。`xradius` 控制水平方向的半径，`yradius` 控制垂直方向的半径。

![0° 到 180° 的椭圆扇形，pie 只画轮廓，fillpie 和 sector 填充并描边，solidpie 只填充](classic-pie.svg)

图中从 0° 逆时针画到 180°。两个半径相等时，也可以直接用 [pieslice](pieslice.md) 画圆扇形。

:::

## 函数签名

```cpp
void sector(
    int x,
    int y,
    int stangle,
    int endangle,
    int xradius,
    int yradius,
    PIMAGE pimg = NULL
);
void sectorf(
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

- `x` 椭圆扇形的圆心 x 坐标。
- `y` 椭圆扇形的圆心 y 坐标。
- `stangle` 椭圆扇形的起始角的角度。
- `endangle` 椭圆扇形的终止角的角度。
- `xradius` 椭圆扇形的 x 轴半径。
- `yradius` 椭圆扇形的 y 轴半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
