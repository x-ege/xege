# putpixel_withalpha

:::{container} illustrated

按前景色的 Alpha 混合前景和原像素的 RGB，保留原像素的 Alpha。图中前景的 Alpha 为 128，蓝色与绿色各占约一半。

![原像素为绿色，Alpha 为 64，蓝色前景的 Alpha 为 128。savealpha 替换 RGB，withalpha 混合 RGB，只有 alphablend 将 Alpha 更新为 160](classic-alpha.svg)

要在混合 RGB 时同步更新 Alpha，用 [putpixel_alphablend](putpixel_alphablend.md)。直接替换 RGB 用 [putpixel_savealpha](putpixel_savealpha.md)。

:::

## 函数签名

```cpp
void putpixel_withalpha(
    int x,
    int y,
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 点的 x 坐标。
- `y` 点的 y 坐标。
- `color` 像素点的 ARGB 颜色。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 其它说明

另有高速版的 putpixel_withalpha_f 函数，参数一样，作用一样，但不进行相对坐标变换和边界检查
（如果越界绘图，要么画错地方，要么程序结果莫名其妙，甚至直接崩溃）
并且必须在窗口锁定绘图模式下才能使用，否则将发生不可预知的结果。
