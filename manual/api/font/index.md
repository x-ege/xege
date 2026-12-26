# 文字输出

## 特殊说明

这里部分函数的最后一个参数为一个 PIMAGE 的参数，是一个可选参数。
如果不填，则绘画到当前页。如果填上，则设置或者绘画到指定的 IMAGE。

| 函数或类型 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [getfont](getfont.md) | 获取当前字体样式 |  |
| [LOGFONT 结构体](logfont.md) | 保存字体样式的结构体 |  |
| [outtext](outtext.md) | 在当前位置输出字符串 |  |
| [outtextrect](outtextrect.md) | 在指定矩形区域内输出字符串 |  |
| [outtextxy](outtextxy.md) | 在指定位置输出字符串 |  |
| [rectprintf](rectprintf.md) | 在指定矩形格式化输出字符串 |  |
| [setfont](setfont.md) | 设置当前字体样式 |  |
| [settextjustify](settextjustify.md) | 设置当前文字对齐方式 |  |
| [textheight](textheight.md) | 获取字符串的高 |  |
| [textwidth](textwidth.md) | 获取字符串的宽 |  |
| [xyprintf](xyprintf.md) | 在指定位置格式化输出字符串 |  |
| [ege_drawtext](ege_drawtext.md) | 在指定位置格式化输出字符串（使用 ARGB 颜色） | 20.08 |
| [ege_xyprintf](ege_xyprintf.md) | 在指定位置格式化输出字符串（使用 ARGB 颜色） | 24.04 |
| [ege_outtextxy](ege_outtextxy.md) | 在指定位置格式化输出字符串（使用 ARGB 颜色） | 24.04 |

```{toctree}
:hidden:
:glob:

*
```
