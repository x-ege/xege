# delay

:::{container} illustrated

让当前线程按毫秒数等待，不主动刷新绘图窗口。它调用 [ege_sleep](ege_sleep.md) 完成等待。

![以等待 20 毫秒为例，单纯的延时只等待，delay_ms 还处理事件和刷新窗口。](time-wait.svg)

执行 `delay(20)` 时，线程至少等待 20 毫秒。要在等待时处理窗口事件并刷新画面，请用 [delay_ms](delay_ms.md)。

:::

## 函数签名

```cpp
void delay(long Milliseconds);
```

## 参数

- `Milliseconds` 要延迟的时间，以毫秒为单位

## 返回值

无。
