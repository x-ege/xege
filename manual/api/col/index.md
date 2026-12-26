# 颜色

| 函数或类型 | 说明 | 最低版本要求 |
| --- | --- | --- |
| [颜色表示](intro.md) | 介绍颜色表示方法 |  |
| [EGERGB](EGERGB.md) | 通过红、绿、蓝颜色分量合成 RGB 颜色 |  |
| [EGEGRAY](EGEGRAY.md) | 由灰度值生成对应的 RGB 灰色 |  |
| [getbkcolor](getbkcolor.md) | 获取当前绘图背景色 |  |
| [getcolor](getcolor.md) | 获取当前绘图前景色 |  |
| [getfillcolor](getfillcolor.md) | 获取当前绘图填充色 |  |
| [getlinecolor](getlinecolor.md) | 获取当前线条颜色 | 24.04 |
| [gettextcolor](gettextcolor.md) | 获取当前文本颜色 | 24.04 |
| [setbkcolor](setbkcolor.md) | 设置当前绘图背景色 |  |
| [setbkcolor_f](setbkcolor_f.md) | 设置清屏时所用的背景色 |  |
| [setbkmode](setbkmode.md) | 设置输出文字时的背景模式 |  |
| [setcolor](setcolor.md) | 设置当前绘图前景色 |  |
| [setlinecolor](setlinecolor.md) | 设置当前线条颜色 |  |
| [settextcolor](settextcolor.md) | 设置当前文本颜色 |  |
| [setfillcolor](setfillcolor.md) | 设置当前绘图填充色 |  |
| [setfontbkcolor](setfontbkcolor.md) | 设置当前文字背景色 |  |
| [ege_setalpha](ege_setalpha.md) | 设置图像透明通道 |  |
| [colorblend](colorblend.md) | RGB 颜色混合 | 24.04 |
| [colorblend_f](colorblend_f.md) | RGB 颜色混合 | 24.04 |
| [alphablend](alphablend.md) | ARGB 颜色混合 | 20.08 |
| [alphablend_f](alphablend_f.md) | 历史接口，当前头文件已移除 |  |
| [getpixel](getpixel.md) | 读取像素颜色 |  |
| [alphablend_premultiplied](alphablend_premultiplied.md) | 预乘 alpha 格式的 ARGB 颜色混合 | 24.04 |
| [EGEGET_R](EGEGET_R.md) | 返回指定颜色中的红色分量 |  |
| [EGEGET_G](EGEGET_G.md) | 返回指定颜色中的绿色分量 |  |
| [EGEGET_B](EGEGET_B.md) | 返回指定颜色中的蓝色分量 |  |
| [EGEGET_A](EGEGET_A.md) | 返回指定颜色中的alpha分量 |  |
| [HSLtoRGB(hsl2rgb)](HSLtoRGB(hsl2rgb).md) | 将 HSL 颜色转换为 RGB 颜色 |  |
| [HSVtoRGB(hsv2rgb)](HSVtoRGB(hsv2rgb).md) | 将 HSV 颜色转换为 RGB 颜色 |  |
| [RGBtoHSL(rgb2hsl)](RGBtoHSL(rgb2hsl).md) | 将 RGB 颜色转换为 HSL 颜色 |  |
| [RGBtoHSV(rgb2hsv)](RGBtoHSV(rgb2hsv).md) | 将 RGB 颜色转换为 HSV 颜色 |  |
| [RGBTOBGR](rgbtobgr.md) | 将 RGB 颜色转换为 BGR 颜色 | 在 20.08 中移除 |
| [RGBtoGRAY(rgb2gray)](RGBtoGRAY(rgb2gray).md) | 将 RGB 颜色转换为灰度颜色 |  |
| [EGERGBA](EGERGBA.md) | 将红、绿、蓝颜色分量和透明度合成 ARGB 颜色 |  |
| [EGEARGB](EGEARGB.md) | 将透明度和红、绿、蓝颜色分量合成 ARGB 颜色 |  |
| [EGEACOLOR](EGEACOLOR.md) | 将透明度和 RGB 颜色合成 ARGB 颜色 |  |
| [EGECOLORA](EGECOLORA.md) | 将 RGB 颜色和透明度合成 ARGB 颜色 |  |
| [EGEGRAYA](EGEGRAYA.md) | 由灰度值和透明度生成对应的灰色 |  |
| [EGEAGRAY](EGEAGRAY.md) | 由灰度值和透明度生成对应的灰色 |  |

特殊说明：
这里部分函数的最后一个参数为一个 PIMAGE 的参数，是一个可选参数。
如果不填，则绘画到当前页。如果填上，则设置或者绘画到指定的IMAGE。

```{toctree}
:hidden:
:glob:

*
```
