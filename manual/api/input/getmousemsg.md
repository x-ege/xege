# GetMouseMsg

获取一个鼠标消息。如果当前鼠标消息队列为空，就一直等待，直到有新消息产生。

## 函数签名

```cpp
MOUSEMSG GetMouseMsg();
```

## 参数

无。

## 返回值

返回 [MOUSEMSG](MOUSEMSG%20.md) 结构体。新代码建议使用 [getmouse](getmouse.md)。
