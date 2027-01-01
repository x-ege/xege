# setrendermode

:::{container} illustrated

选择窗口的刷新时机。`RENDER_AUTO` 自动更新窗口。使用 `RENDER_MANUAL` 时，可以先清屏、更新位置、画完图形，再统一刷新窗口。

![手动渲染的动画循环依次清屏、更新、绘图，在帧末刷新窗口](../../tutorial/frame-loop.svg)

动画中可在每帧末尾调用 [delay_fps](../time/delay_fps.md) 刷新并控制帧率。只需要刷新时用 [flushwindow](flushwindow.md)。

:::

## 函数签名

```cpp
void setrendermode(rendermode_e mode);
```

## 参数

- `mode` 渲染模式，有以下两个值：

| 模式 | 说明 |
| --- | --- |
| RENDER_AUTO (默认) | 自动渲染模式，用于简单绘图，自动更新窗口 |
| RENDER_MANUAL (推荐) | 手动渲染模式，用于复杂绘图、制作动画和游戏等，在帧末调用 `flushwindow()`、`delay_fps()` 或 `delay_ms()` 等函数刷新窗口，可减少闪烁 |

## 返回值

无。

## 示例代码

```cpp
setrendermode(RENDER_MANUAL);
```
