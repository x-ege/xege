# outtextxy

:::{container} illustrated

在指定坐标输出字符串或单个字符。默认对齐方式下，`(x, y)` 是文字布局的左上角。

![蓝点标出 (x, y)，默认左对齐、顶部对齐时 Hello World 从该点向右下方排布](font-point.svg)

例如，`outtextxy(10, 20, "Hello World")` 将图中的蓝点放在 `(10, 20)`。用 [settextjustify](settextjustify.md) 可以改变文字相对于该点的位置。

:::

## 函数签名

```cpp
void outtextxy(int x, int y, const char* text, PIMAGE pimg = NULL);
void outtextxy(int x, int y, const wchar_t* text, PIMAGE pimg = NULL);
void outtextxy(int x, int y, char c, PIMAGE pimg = NULL);
void outtextxy(int x, int y, wchar_t c, PIMAGE pimg = NULL);
```

## 参数

- `x` 文本输出位置的 x 坐标(文本实际位置与文本对齐方式、文本倾斜角度等相关)。
- `y` 文本输出位置的 y 坐标(文本实际位置与文本对齐方式、文本倾斜角度等相关)。
- `text` 要输出的文本内容。
- `c` 要输出的字符。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

```cpp
// 示例1：输出固定内容的字符串
const char* greeting = "Hello World";
outtextxy(10, 20, greeting);

// 示例2：输出字符
char c = 'A';
outtextxy(10, 40, c);

// 示例3：输出格式化字符串。先将数字格式化输出成字符串再输出。
char s[32];
snprintf(s, sizeof(s), "value:%d", 1024);
outtextxy(10, 60, s);

// 示例3 可以直接用 xyprintf 代替
xyprintf(10, 60, "value:%d", 1024);
```
