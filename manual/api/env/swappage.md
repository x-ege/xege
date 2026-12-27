# swappage

:::{container} illustrated

在第 0、1 页之间交替绘图和显示。例如当前显示第 0 页，在第 1 页画好蓝圆后调用 `swappage()`，第 1 页成为显示页，第 0 页用于下一帧绘图。

![交换前，第 0 页显示绿方块，在第 1 页画蓝圆。交换后显示第 1 页，接下来在第 0 页绘图](env-pages.svg)

函数先选择显示当前活动页，再把活动页设为 `1 - page`。若使用第 2、3 页，请分别调用 [setvisualpage](setvisualpage.md) 和 [setactivepage](setactivepage.md)。

:::

## 函数签名

```cpp
void swappage();
```

## 参数

无。

## 返回值

无。
