# setlinewidth

设置当前线宽。

## 函数签名

```cpp
void setlinewidth(float width, PIMAGE pimg = NULL);
```

## 参数

- `width` 线形宽度。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
