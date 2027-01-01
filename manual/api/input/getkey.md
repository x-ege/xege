# getkey

:::{container} illustrated

从键盘消息队列中取出一条消息。队列为空时，函数会等待下一条消息。

![检查后仍有按下、字符 7、松开三条消息，读取一次后剩下两条，清空后没有消息](input-key-queue.svg)

图中第一次调用返回按下消息，第二次调用返回字符 `7`。要避免等待，可以先调用 [kbmsg](kbmsg.md)。

:::

## 函数签名

```cpp
key_msg getkey();
```

## 参数

无。

## 返回值

返回一条 [key_msg](key_msg.md) 消息。
