# setcaption

:::{container} illustrated

设置绘图窗口的标题。调用 `setcaption(L"我的画布")` 后，标题栏会显示“我的画布”。

![窗口标题栏显示“我的画布”，下方白色区域是绘图区。](env-title.svg)

窗口标题位于绘图区之外。要在画布内的指定坐标显示文字，请使用 [outtextxy](../font/outtextxy.md)。

:::

## 函数签名

```cpp
void setcaption(const char*  caption);
void setcaption(const wchar_t* caption);
```

## 参数

- `caption` 指定要设置的标题字符串。

## 返回值

无。
