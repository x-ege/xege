# putpixel_savealpha

:::{container} illustrated

把前景色的 RGB 三个通道直接写入指定像素，保留该像素原来的 Alpha 值。图中写入蓝色前景后，像素的 RGB 变为蓝色，Alpha 仍为 64。

![原像素为绿色，Alpha 为 64，蓝色前景的 Alpha 为 128。savealpha 替换 RGB，withalpha 混合 RGB，只有 alphablend 将 Alpha 更新为 160](classic-alpha.svg)

若要按前景色的 Alpha 混合两种颜色，同时保留原像素的 Alpha，用 [putpixel_withalpha](putpixel_withalpha.md)。

:::

## 函数签名

```cpp
void putpixel_savealpha(
    int x,
    int y,
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 点的 x 坐标。
- `y` 点的 y 坐标。
- `color` 像素点的 RGB 颜色（忽略 Alpha 值）。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 其它说明

另有高速版的putpixel_savealpha_f函数，参数一样，作用一样，但不进行相对坐标变换和边界检查
（如果越界绘图，要么画错地方，要么程序结果莫名其妙，甚至直接崩溃）
并且必须在窗口锁定绘图模式下才能使用，否则将发生不可预知的结果。
