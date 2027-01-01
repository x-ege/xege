# delay_jfps

:::{container} illustrated

按目标帧率控制动画节奏。若本帧已经错过预定的刷新时间，可以跳过这次刷新。

![三次循环中第二次跳过刷新，只将两帧计入刷新率。](time-frames.svg)

图中第二次循环跳过刷新，三次循环只显示了两帧。程序仍执行了本轮的绘图代码。需要每次都刷新时请用 [delay_fps](delay_fps.md)。

:::

## 函数签名

```cpp
void delay_jfps(int fps);
void delay_jfps(long fps);
void delay_jfps(double fps);
```

## 参数

- `fps` 目标帧率。每帧的目标间隔为 `1000 / fps` 毫秒。跳过刷新时仍更新帧率统计，但不增加已刷新帧数。

## 返回值

无。
