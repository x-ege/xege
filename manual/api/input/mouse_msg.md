# mouse_msg 结构体

:::{container} illustrated

[getmouse](getmouse.md) 返回鼠标消息。先调用 [mousemsg](mousemsg.md) 检查队列，可避免在没有消息时等待。

![在 640 × 480 窗口的中心按下左键，指针坐标为 (320, 240)](../../tutorial/mouse-position.svg)

图中左键按下时，`is_down()` 和 `is_left()` 都返回 `true`。成员 `x`、`y` 记录事件发生时的坐标 `(320, 240)`。

:::

## 数据成员

| 类型 | 成员 | 说明 |
| --- | --- | --- |
| `int` | `x`、`y` | 鼠标位置 |
| `mouse_msg_e` | `msg` | 消息类型，包括按下、释放、移动和滚轮 |
| `unsigned int` | `flags` | 按钮、修饰键和双击标志。可用 `flags & mouse_flag_ctrl` 和 `flags & mouse_flag_shift` 检查修饰键 |
| `int` | `wheel` | 滚轮增量 |

## 成员函数

这些查询函数都返回 `bool`，可在 `const mouse_msg` 上调用。

- `is_move()`、`is_down()`、`is_up()` 判断消息是否为移动、按下或释放。
- `is_left()`、`is_mid()`、`is_right()` 检查左键、中键和右键的标志。
- `is_x1()` 和 `is_x2()` 检查两个扩展按键的标志。
- `is_wheel()` 判断是否为滚轮消息，增量见 `wheel`。
- `is_doubleclick()` 检查双击标志。

## 示例代码

在窗口的消息循环中读取鼠标事件。完整程序见[第 15 课](../../tutorial/15.md)。

```cpp
while (mousemsg()) {
    const mouse_msg event = getmouse();
    if (event.is_down() && event.is_left()) {
        circle(event.x, event.y, 8);
    }
}
```
