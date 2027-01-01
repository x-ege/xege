# flushkey

:::{container} illustrated

清空键盘消息缓冲区，丢弃尚未读取的消息。

![检查后仍有按下、字符 7、松开三条消息，读取一次后剩下两条，清空后没有消息](input-key-queue.svg)

图中已经读出了按下消息。此时调用 `flushkey()`，剩下的字符 `7` 和松开消息都会被丢弃。

:::

## 函数签名

```cpp
void flushkey();
```

## 参数

无。

## 返回值

无。
