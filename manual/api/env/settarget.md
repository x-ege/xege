# settarget

设置当前绘图目标。

## 函数签名

```cpp
int settarget(PIMAGE pbuf);
```

## 参数

- `pbuf` 绘图目标图像。参数为 NULL 时目标为窗口。

## 返回值

当前实现返回 0。释放目标图像前应先调用 `settarget(NULL)` 恢复到当前绘图页。
