# getfps

:::{container} illustrated

读取最近一次统计的窗口刷新率。累计满 0.5 秒后才更新读数。

![0.5 秒内刷新的 30 帧相当于每秒 60 帧。](time-fps.svg)

例如在 0.5 秒内刷新了 30 帧，读数为 60 FPS。频繁调用 `getfps()` 只会读到最近的统计结果。

:::

## 函数签名

```cpp
float getfps();
```

## 参数

无。

## 返回值

当前统计的帧率，单位为帧每秒。请在绘图循环中配合 [delay_fps](../time/delay_fps.md) 使用。

## 示例代码

见[动画与帧率显示](../../tutorial/23.md)。
