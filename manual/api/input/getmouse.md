# getmouse

获取一个鼠标消息。如果当前鼠标消息队列为空，就一直等待，直到有新消息产生。

## 函数签名

```cpp
mouse_msg getmouse();
```

## 参数

无。

## 返回值

返回一条 [mouse_msg](mouse_msg.md) 消息。
