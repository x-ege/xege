# ege_setpattern_none

设置高级函数颜色填充模式为默认颜色填充模式，即以 setfillcolor() 设置的填充颜色填充。

## 函数签名

```cpp
void ege_setpattern_none(
    PIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
