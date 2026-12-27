# setviewport

:::{container} illustrated

设置绘图视口。视口左上角成为新的坐标原点，`clip` 决定是否裁掉超出边界的部分。

![窗口中的 (200, 100) 成为视口原点，第二行文字超出下边界而被裁剪](../../tutorial/viewport.svg)

图中左上角为 `(200, 100)`，右下边界为 `(330, 130)`。在 `(0, 0)` 输出的文字从新原点开始。参见[视口裁剪](../../tutorial/8.md)。

:::

## 函数签名

```cpp
void setviewport(
    int left,
    int top,
    int right,
    int bottom,
    int clip = 1,
    PIMAGE pimg = NULL
);
```

## 参数

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| left | int | 视口区域左边界的 x 坐标 |
| top | int | 视口区域上边界的 y 坐标 |
| right | int | 视口区域右边界的 x 坐标 |
| bottom | int | 视口区域下边界的 y 坐标 |
| clip | int | 视口区域的裁剪标志。如果为 true，则超出视口区域的绘图将会被裁剪掉。 |
| pimg | PIMAGE | 设置视口区域的目标图像（ NULL 为窗口） |

设置视口区域后，区域左上角坐标 (left, top) 将成为新的原点，右下角坐标为 (right-1, bottom-1)。

## 返回值

无。

## 示例代码

:::{container} example-output

<img loading="lazy" width="720" height="450" src="../../_static/examples/windows.webp" alt="三扇竖直的窗内，太阳从左移到右，蓝色山坡逐渐升高">

**三扇小窗**
每扇窗宽 180、高 290。设置视口后，`(0, 0)` 就是这扇窗的左上角。把最后一个参数改为 `false`，看看圆会怎样越过窗框。

:::

[下载 windows.cpp](../../demo/windows.cpp)

```{literalinclude} ../../demo/windows.cpp
:language: cpp
```
