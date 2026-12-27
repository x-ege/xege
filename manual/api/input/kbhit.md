# kbhit

:::{container} illustrated

检查是否有可供 [getch](getch.md) 读取的键盘输入。输入数字 `7` 时，`kbhit()` 会跳过数字键的按下消息，保留字符消息供读取。

![按下数字键 7，产生字符 7，再松开按键，字符 7 的十进制编码为 55](../../tutorial/key-events.svg)

如果还要处理按下和松开，请用 [kbmsg](kbmsg.md) 检查队列，再用 [getkey](getkey.md) 逐条读取。

:::

## 函数签名

```cpp
int kbhit();
```

## 参数

无。

## 返回值

有可读的键盘输入时返回非零值，否则返回 0。
