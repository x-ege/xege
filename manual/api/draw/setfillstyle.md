# setfillstyle

设置当前填充类型。该函数的自定义填充部分尚不支持。

## 函数签名

```cpp
void setfillstyle(
    int pattern,
    color_t color,
    PIMAGE pimg = NULL
);
```

## 参数

- `pattern` 填充类型，可以是以下宏或值：

| 宏 | 值 | 含义 |
| --- | --- | --- |
| EMPTY_FILL | 0 | 以背景色填充 |
| SOLID_FILL | 1 | 固实填充 |
| LINE_FILL | 2 | --- fill |
| LTSLASH_FILL | 3 | /// fill |
| SLASH_FILL | 4 | /// fill with thick lines |
| BKSLASH_FILL | 5 | \\\ fill with thick lines |
| LTBKSLASH_FILL | 6 | \\\ fill |
| HATCH_FILL | 7 | light hatch fill |
| XHATCH_FILL | 8 | heavy cross hatch fill |
| INTERLEAVE_FILL | 9 | interleaving line fill |
| WIDE_DOT_FILL | 10 | Widely spaced dot fill |
| CLOSE_DOT_FILL | 11 | Closely spaced dot fill |
| USER_FILL | 12 | user defined fill |

- `color` 填充颜色。

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

```cpp
setfillstyle(SOLID_FILL, BLUE);
```
