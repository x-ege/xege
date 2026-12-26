# textheight

获取文本的高度（根据当前设置的字体和大小等参数来计算，以像素为单位）

## 函数签名

```cpp
int textheight(const char* text, PCIMAGE pimg = NULL);
int textheight(const wchar_t* text, PCIMAGE pimg = NULL);
int textheight(char c, PCIMAGE pimg = NULL);
int textheight(wchar_t c, PCIMAGE pimg = NULL);
```

## 参数

- `text`、`c` 要测量的文本内容。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

文本实际占用的像素高度。
