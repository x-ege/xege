# ege_sleep

:::{container} illustrated

暂停当前线程，时长以毫秒为单位。[delay](delay.md) 也使用这个函数，不主动刷新窗口。

![以等待 20 毫秒为例，单纯的延时只等待，delay_ms 还处理事件和刷新窗口。](time-wait.svg)

图中两行分别表示单纯等待和带刷新的等待。需要处理窗口事件时，可用 [delay_ms](delay_ms.md)。

:::

## 函数签名

```cpp
void ege_sleep(long Milliseconds);
```

## 参数

- `Milliseconds` 要延迟的时间，以毫秒为单位

## 返回值

无。
