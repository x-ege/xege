# flushwindow

:::{container} illustrated

将当前显示页的内容刷新到窗口。使用手动渲染时，先完成一帧中的清屏、更新和绘图，再调用 `flushwindow()` 显示这一帧。

![手动渲染的动画循环依次清屏、更新、绘图，在帧末刷新窗口](../../tutorial/frame-loop.svg)

如果是在另一页绘图，先用 [setvisualpage](setvisualpage.md) 选中那一页。动画需要控制帧率时，可直接用 [delay_fps](../time/delay_fps.md) 刷新并等待。

:::

## 函数签名

```cpp
void flushwindow();
```

## 参数

无。

## 返回值

无。
