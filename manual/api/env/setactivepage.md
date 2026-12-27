# setactivepage

:::{container} illustrated

选择接下来要绘制的页面。窗口默认显示第 0 页。调用 `setactivepage(1)` 后，可以在第 1 页画蓝圆，窗口仍显示第 0 页的绿色方块。

![交换前，第 0 页显示绿方块，在第 1 页画蓝圆。交换后显示第 1 页，接下来在第 0 页绘图](env-pages.svg)

完成绘制后，用 [setvisualpage](setvisualpage.md) 选择显示第 1 页。若要同时切回第 0 页绘图，可直接用 [swappage](swappage.md)。

:::

## 函数签名

```cpp
void setactivepage(int page);
```

## 参数

- `page` 绘图页索引，一共 4 个绘图页，取值范围：[0, 3]。初始化环境后，当前绘图页默认为绘图页 0。

## 返回值

无。
