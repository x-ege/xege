# flushmouse

:::{container} illustrated

清空鼠标消息缓冲区，丢弃尚未读取的消息。

![检查后依次有移动、左键按下和左键松开三条消息，取出移动后剩两条，清空后没有消息](input-mouse-queue.svg)

图中已经读出了移动消息。此时调用 `flushmouse()`，按下和松开消息都会被丢弃，指针位置保持不变。

:::

## 函数签名

```cpp
void flushmouse();
```

## 参数

无。

## 返回值

无。
