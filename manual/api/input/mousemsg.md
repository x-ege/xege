# mousemsg

:::{container} illustrated

检查鼠标消息队列中是否有待处理的消息。重复检查不会取走队首消息。

![检查后依次有移动、左键按下和左键松开三条消息，取出移动后剩两条，清空后没有消息](input-mouse-queue.svg)

图中移动消息排在最前面。调用一次 [getmouse](getmouse.md) 取出它后，队列里还剩两条左键消息。

:::

## 函数签名

```cpp
int mousemsg();
```

## 参数

无。

## 返回值

如果存在鼠标消息，返回 1；否则返回 0。
