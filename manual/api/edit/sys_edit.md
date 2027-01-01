# sys_edit

:::{container} illustrated

在图形窗口内创建 Windows 原生 EDIT 输入框。包含 `<graphics.h>` 和 `<ege/sys_edit.h>`。macOS 和 Linux 上 `create` 返回 `grError`。

![输入框左上角位于 (24, 24)，宽 200 像素，高 32 像素，初始文字为 EGE](input-edit.svg)

下方示例用 `move(24, 24)` 定位输入框的左上角，用 `size(200, 32)` 设置宽高。调用 `visible(true)` 后才会显示输入框。

:::

## 创建与销毁

```cpp
int create(bool multiline = false, int scrollbar = 2);
int destroy();
```

先创建绘图窗口，再调用 `create`。`multiline` 控制是否允许多行输入，`scrollbar` 是保留参数。成功返回 `grOk`，输入框初始隐藏，失败返回 `grError`。

`destroy` 销毁已创建的控件，成功返回 1。无控件或销毁失败时返回 0。对象析构时也会调用它。

## 位置与焦点

```cpp
void move(int x, int y);
void size(int w, int h);
void visible(bool bvisible);
void setfocus();
int getx() const;
int gety() const;
int getw() const;
int geth() const;
int width() const;
int height() const;
```

`move` 设置左上角坐标，`size` 设置宽高。`getx` 和 `gety` 返回位置，`getw` 和 `geth` 分别等价于 `width` 和 `height`。显示后调用 `setfocus` 接收键盘输入。

## 文本与样式

```cpp
void settext(LPCSTR text);
void settext(LPCWSTR text);
void gettext(int maxlen, LPSTR text);
void gettext(int maxlen, LPWSTR text);
void setmaxlen(int maxlen);
void setreadonly(bool readonly);
void select(int start = 0, int end = -1);
void setbgcolor(color_t bgcolor);
void setcolor(color_t color);
void setfont(int h, int w, LPCSTR fontface);
void setfont(int h, int w, LPCWSTR fontface);
void setborder(bool border);
```

- `settext` 写入初始文字，`gettext` 将文字读入调用者提供的缓冲区。`maxlen` 不得超过缓冲区可容纳的字符数，需为结尾空字符保留空间。
- `setmaxlen` 限制输入长度，`setreadonly(true)` 禁止编辑。`select()` 默认全选。
- `setbgcolor`、`setcolor` 分别修改背景和文字颜色。`setfont` 指定字高、字宽及字体名，字宽为 0 时自动选择。`setborder` 控制边框。

## 示例代码

以下片段在 `initgraph` 之后执行。让 `box` 存活到交互结束。

```cpp
sys_edit box;
if (box.create() == grOk) {
    box.move(24, 24);
    box.size(200, 32);
    box.settext(L"EGE");
    box.visible(true);
    box.setfocus();
}
```
