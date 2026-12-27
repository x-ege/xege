# setvisualpage

:::{container} illustrated

选择下次刷新时窗口显示的页面。用 [setactivepage](setactivepage.md) 切到第 1 页画好蓝圆后，调用 `setvisualpage(1)` 后再用 [flushwindow](flushwindow.md) 刷新，窗口就会显示蓝圆。

![交换前，第 0 页显示绿方块，在第 1 页画蓝圆。交换后显示第 1 页，接下来在第 0 页绘图](env-pages.svg)

显示页和绘图页可以分别设置。要像图中下排那样在第 0 页绘制下一帧，再调用 `setactivepage(0)`。

:::

## 函数签名

```cpp
void setvisualpage(int page);
```

## 参数

- `page` 绘图页索引，一共 4 个绘图页，取值范围：[0, 3]。初始化环境后，默认显示绘图页 0。

## 返回值

无。
