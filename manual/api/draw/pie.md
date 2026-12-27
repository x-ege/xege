# pie

:::{container} illustrated

画椭圆扇形的轮廓，保留内部原有的图像。`xRadius` 和 `yRadius` 分别决定水平和垂直半径。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

![0° 到 180° 的椭圆扇形，pie 只画轮廓，fillpie 和 sector 填充并描边，solidpie 只填充](classic-pie.svg)

从 0° 逆时针画到 180° 得到上半个椭圆及其底边。需要填充时用 [fillpie](fillpie.md)。

:::

## 函数签名

```cpp
void pie(
    int x,
    int y,
    int stangle,
    int endangle,
    int xRadius,
    int yRadius,
    PIMAGE pimg = NULL
);

void pief(
    float x,
    float y,
    float stangle,
    float endangle,
    float xRadius,
    float yRadius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 饼形的圆心 x 坐标。
- `y` 饼形的圆心 y 坐标。
- `stangle` 饼形的起始角的角度。
- `endangle` 饼形的终止角的角度。
- `xRadius` 饼形的水平半径。
- `yRadius` 饼形的垂直半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
