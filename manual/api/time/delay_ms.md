# delay_ms

:::{container} illustrated

按毫秒数安排等待，期间处理窗口事件并刷新画面。传入 0 时不额外等待。

![以等待 20 毫秒为例，单纯的延时只等待，delay_ms 还处理事件和刷新窗口。](time-wait.svg)

执行 `delay_ms(20)` 时，处理事件和刷新画面所用的时间也算在这 20 毫秒内。只需要暂停线程时可用 [delay](delay.md)。

:::

## 函数签名

```cpp
void delay_ms(long Milliseconds);
```

## 参数

- `Milliseconds` 要延迟的时间，以毫秒为单位

## 返回值

无。
