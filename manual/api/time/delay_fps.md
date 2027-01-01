# delay_fps

:::{container} illustrated

按目标帧率延时并刷新窗口，同时更新 FPS 计数值。

![动画循环的清屏、更新、绘图和刷新四个步骤](../../tutorial/frame-loop.svg)

[动画主循环](../../tutorial/21.md)在每一帧末尾调用 `delay_fps(60)`，目标是每秒 60 帧。实际帧率也取决于每帧的处理时间。

:::

## 函数签名

```cpp
void delay_fps(int fps);
void delay_fps(long fps);
void delay_fps(double fps);
```

## 参数

- `fps` 要得到的帧率，平均延迟 1000/fps 毫秒,并更新 FPS 计数值。这个函数一秒最多能调用 fps 次。

## 返回值

无。
