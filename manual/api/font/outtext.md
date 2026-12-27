# outtext

:::{container} illustrated

从当前绘图位置输出字符串或单个字符。可以先调用 [moveto](../draw/moveto.md) 设置当前点。

![蓝点标出 (x, y)，默认左对齐、顶部对齐时 Hello World 从该点向右下方排布](font-point.svg)

例如，先调用 `moveto(10, 20)`，再调用 `outtext("Hello World")`。在默认对齐方式下，文字从 `(10, 20)` 开始向右排布。

:::

## 函数签名

```cpp
void outtext(const char* text, PIMAGE pimg = NULL);
void outtext(const wchar_t* text, PIMAGE pimg = NULL);
void outtext(char c, PIMAGE pimg = NULL);
void outtext(wchar_t c, PIMAGE pimg = NULL);
```

## 参数

- `text` 要输出的文本内容。
- `c` 要输出的字符。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

```cpp
// 输出字符串
char s[] = "Hello World";
outtext(s);
// 输出字符
char c = 'A';
outtext(c);
// 输出数值，先将数字格式化输出为字符串
char number[5];
snprintf(number, sizeof(number), "%d", 1024);
outtext(number);
```
