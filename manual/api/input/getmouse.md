# getmouse

:::{container} illustrated

从鼠标消息队列中取出一条消息。队列为空时，函数会等待下一条消息。

![在 640 × 480 窗口的中心按下左键，指针坐标为 (320, 240)](../../tutorial/mouse-position.svg)

返回的 [mouse_msg](mouse_msg.md) 包含鼠标位置和按键状态。[第 15 课](../../tutorial/15.md)演示了如何区分移动、按下和松开。

:::

## 函数签名

```cpp
mouse_msg getmouse();
```

## 参数

无。

## 返回值

返回一条 [mouse_msg](mouse_msg.md) 消息。
