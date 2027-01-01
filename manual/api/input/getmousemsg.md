# GetMouseMsg

:::{container} illustrated

从鼠标消息队列中取出一条消息。队列为空时，函数会等待下一条消息。

![在 640 × 480 窗口的中心按下左键，指针坐标为 (320, 240)](../../tutorial/mouse-position.svg)

图中的左键按下消息记录了点击位置 `(320, 240)`。即使之后移动了指针，读取这条消息时仍会得到点击时的坐标。

:::

## 函数签名

```cpp
MOUSEMSG GetMouseMsg();
```

## 参数

无。

## 返回值

返回 [MOUSEMSG](MOUSEMSG%20.md) 结构体。新代码建议使用 [getmouse](getmouse.md)。
