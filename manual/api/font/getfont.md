# getfont

获取图像(窗口)所设置的字体样式。

## 函数签名

```cpp
void getfont(LOGFONTW *font, PCIMAGE pimg = NULL);
void getfont(LOGFONTA *font, PCIMAGE pimg = NULL);
```

## 参数

- `font` 指向 LOGFONT 结构体的指针。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
