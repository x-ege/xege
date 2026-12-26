# clearviewport

清除视口区域内容(用背景色填充)，相当于对视口区域进行 cleardevice() 操作。

## 函数签名

```cpp
void clearviewport(
    PIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
