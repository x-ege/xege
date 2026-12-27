# api_sleep

:::{container} illustrated

让当前线程等待指定的毫秒数，实际时长取决于系统调度。可用于工作线程。

![以等待 20 毫秒为例，单纯的延时只等待，delay_ms 还处理事件和刷新窗口。](time-wait.svg)

与图中第一行的 [delay](delay.md) 一样，`api_sleep` 不处理绘图窗口的刷新。绘图线程需要刷新窗口时可用 [delay_ms](delay_ms.md)。

:::

## 函数签名

```cpp
void api_sleep(long ms);
```

## 参数

- `ms` 要延迟的时间，以毫秒为单位，传入 0 时不要求额外的等待时间。

## 返回值

无。
