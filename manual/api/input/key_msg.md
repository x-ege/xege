# key_msg 结构体

:::{container} illustrated

[getkey](getkey.md) 返回一条键盘消息。可以先用 [kbmsg](kbmsg.md) 检查消息队列。

![按下数字键 7，产生字符 7，再松开按键，字符 7 的十进制编码为 55](../../tutorial/key-events.svg)

用 `msg` 区分按下、字符和松开。图中第二条消息的 `msg` 是 `key_msg_char`，`key` 是字符 `'7'` 的编码 `55`。

:::

## 类型定义

```cpp
struct key_msg {
    int key;
    key_msg_e msg;
    unsigned int flags;
};
```

## 成员

`msg` 指定消息类型。

| 值 | 含义 |
| --- | --- |
| key_msg_down | 按键按下消息。 |
| key_msg_up | 按键弹起消息。 |
| key_msg_char(20.08 起) | 键盘字符输入消息。 |

当 `msg` 为 `key_msg_down` 或 `key_msg_up` 时，`key` 表示[按键键码](key_code_e.md)。当 `msg` 为 `key_msg_char` 时，`key` 表示字符。编码取决于 [Unicode 消息设置](../env/getunicodecharmessage.md) 和 [代码页](../env/getcodepage.md)。

`flags` 可以包含多个标志。用按位与运算符 `&` 检查单个标志。

| 值 | 含义 |
| --- | --- |
| key_flag_shift | 同时按下了 Shift 键 |
| key_flag_ctrl | 同时按下了 Ctrl 键 |
| key_flag_first_down(24.04) | 按键按下后发送的第一个按下消息(按键长按时，利用此标志位可以将其与后面连续发送的按下消息区分开) |
