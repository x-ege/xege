# gettarget

:::{container} illustrated

读取最近一次 [settarget](settarget.md) 指定的目标。传入离屏图像 `img` 后，`gettarget()` 返回该指针。调用 `settarget(NULL)` 切回窗口后，返回值为 `NULL`。

![同样的画圆操作，目标为 img 时写入离屏图像，目标为 NULL 时写入窗口的活动绘图页](env-target.svg)

切换活动页不会更新这里保存的指针。从离屏图像切换到指定绘图页时，先用 `settarget(NULL)` 切回窗口，再调用 [setactivepage](setactivepage.md)。

:::

## 函数签名

```cpp
PIMAGE gettarget();
```

## 参数

无。

## 返回值

最近一次 `settarget` 指定的图像指针。默认值为 `NULL`，表示使用窗口活动页。
