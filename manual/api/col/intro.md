# 颜色表示

:::{container} illustrated

EGE 用一个 `color_t` 表示颜色。把八位十六进制数从左到右每两位分成一组，就能读出 Alpha、红、绿、蓝四个分量。

![0x801A73E8 从高位到低位依次是 A、R、G、B，十进制值为 128、26、115、232](color-argb.svg)

例如 `0x801A73E8` 中的 `80` 是十六进制的 128。用 [EGERGB](EGERGB.md) 只指定红、绿、蓝时，Alpha 默认为 `FF`，即完全不透明。

:::

设置绘图色有以下几种办法：
1. 用十六进制颜色码的颜色表示，形式为：
(注：以#开头的十六进制颜色码是通用表达形式，在 C/C++ 中需要以 0x 开头的十六进制数来代替)

| 颜色类型 | 十六进制颜色码 | 在 ege 对应的十六进制数值 |
| --- | --- | --- |
| RGB 颜色 | #RGB | 0xFFRRGGBB |
| RGB 颜色 | #RRGGBB | 0xFFRRGGBB |
| ARGB 颜色 | #AARRGGBB | 0xAARRGGBB |

| 颜色 | 十六进制数值 | 说明 |
| --- | --- | --- |
| RGB | 0xFFRRGGBB | RR = 红，GG = 绿，BB = 蓝 |
| ARGB | 0xAARRGGBB | AA = 透明度，RR = 红，GG = 绿，BB = 蓝 |

如果一些绘图函数使用的是ARGB颜色，则透明度不能为0，否则看不到绘制图形。

2. 用 EGERGB(), EGEARGB() 宏合成颜色。

| 宏 | 对应的十六进制形式 | 说明 |
| --- | --- | --- |
| EGERGB(RR, GG, BB) | 0xFFRRGGBB | RR = 红，GG = 绿，BB = 蓝 |
| EGEARGB(AA, RR, GG, BB) | 0xAARRGGBB | AA = 透明度，RR = 红，GG = 绿，BB = 蓝 |

3. 用 hsl2rgb、hsv2rgb 转换其他色彩模型到 RGB 颜色。详见 hsl2rgb、hsv2rgb。

4. 用预定义颜色，如下：

## 20.08 及之前的版本

| 常量 | 值 | 颜色 | 常量 | 值 | 颜色 |
| --- | --- | --- | --- | --- | --- |
| BLACK | EGERGB(0x00, 0x00, 0x00) | <span class="swatch" style="background:#000000"></span> #000000黑 | DARKGRAY | EGERGB(0x54, 0x54, 0x54) | <span class="swatch" style="background:#545454"></span> #545454深灰 |
| BLUE | EGERGB(0x00, 0x00, 0xA8) | <span class="swatch" style="background:#0000A8"></span> #0000A8蓝 | LIGHTBLUE | EGERGB(0x54, 0x54, 0xFC) | <span class="swatch" style="background:#5454FC"></span> #5454FC亮蓝 |
| GREEN | EGERGB(0x00, 0xA8 ,0x00) | <span class="swatch" style="background:#00A800"></span> #00A800绿 | LIGHTGREEN | EGERGB(0x54, 0xFC, 0x54) | <span class="swatch" style="background:#54FC54"></span> #54FC54亮绿 |
| CYAN | EGERGB(0x00, 0xA8, 0xA8) | <span class="swatch" style="background:#00A8A8"></span> #00A8A8青 | LIGHTCYAN | EGERGB(0x54, 0xFC, 0xFC) | <span class="swatch" style="background:#54FCFC"></span> #54FCFC亮青 |
| RED | EGERGB(0xA8, 0x00, 0x00) | <span class="swatch" style="background:#A80000"></span> #A80000红 | LIGHTRED | EGERGB(0xFC, 0x54, 0x54) | <span class="swatch" style="background:#FC5454"></span> #FC5454亮红 |
| MAGENTA | EGERGB(0xA8, 0x00, 0xA8) | <span class="swatch" style="background:#A800A8"></span> #A800A8紫 | LIGHTMAGENTA | EGERGB(0xFC, 0x54, 0xFC) | <span class="swatch" style="background:#FC54FC"></span> #FC54FC亮紫 |
| BROWN | EGERGB(0xA8, 0xA8, 0x00) | <span class="swatch" style="background:#A8A800"></span> #A8A800棕 | YELLOW | EGERGB(0xFC, 0xFC, 0x54) | <span class="swatch" style="background:#FCFC54"></span> #FCFC54黄 |
| LIGHTGRAY | EGERGB(0xA8, 0xA8, 0xA8) | <span class="swatch" style="background:#A8A8A8"></span> #A8A8A8浅灰 | WHITE | EGERGB(0xFC, 0xFC, 0xFC) | <span class="swatch" style="background:#FCFCFC"></span> #FCFCFC白 |

## ege 24.04 版本

| 常量 | 值 | 颜色 |
| --- | --- | --- |
| ALICEBLUE | EGERGB(0xF0, 0xF8, 0xFF) | <span class="swatch" style="background:#F0F8FF"></span> #F0F8FF |
| ANTIQUEWHITE | EGERGB(0xFA, 0xEB, 0xD7) | <span class="swatch" style="background:#FAEBD7"></span> #FAEBD7 |
| AQUA | EGERGB(0x00, 0xFF, 0xFF) | <span class="swatch" style="background:#00FFFF"></span> #00FFFF |
| AQUAMARINE | EGERGB(0x7F, 0xFF, 0xD4) | <span class="swatch" style="background:#7FFFD4"></span> #7FFFD4 |
| AZURE | EGERGB(0xF0, 0xFF, 0xFF) | <span class="swatch" style="background:#F0FFFF"></span> #F0FFFF |
| BEIGE | EGERGB(0xF5, 0xF5, 0xDC) | <span class="swatch" style="background:#F5F5DC"></span> #F5F5DC |
| BISQUE | EGERGB(0xFF, 0xE4, 0xC4) | <span class="swatch" style="background:#FFE4C4"></span> #FFE4C4 |
| BLACK | EGERGB(0x00, 0x00, 0x00) | <span class="swatch" style="background:#000000"></span> #000000 |
| BLANCHEDALMOND | EGERGB(0xFF, 0xEB, 0xCD) | <span class="swatch" style="background:#FFEBCD"></span> #FFEBCD |
| BLUE | EGERGB(0x00, 0x00, 0xFF) | <span class="swatch" style="background:#0000FF"></span> #0000FF |
| BLUEVIOLET | EGERGB(0x8A, 0x2B, 0xE2) | <span class="swatch" style="background:#8A2BE2"></span> #8A2BE2 |
| BROWN | EGERGB(0xA5, 0x2A, 0x2A) | <span class="swatch" style="background:#A52A2A"></span> #A52A2A |
| BURLYWOOD | EGERGB(0xDE, 0xB8, 0x87) | <span class="swatch" style="background:#DEB887"></span> #DEB887 |
| CADETBLUE | EGERGB(0x5F, 0x9E, 0xA0) | <span class="swatch" style="background:#5F9EA0"></span> #5F9EA0 |
| CHARTREUSE | EGERGB(0x7F, 0xFF, 0x00) | <span class="swatch" style="background:#7FFF00"></span> #7FFF00 |
| CHOCOLATE | EGERGB(0xD2, 0x69, 0x1E) | <span class="swatch" style="background:#D2691E"></span> #D2691E |
| CORAL | EGERGB(0xFF, 0x7F, 0x50) | <span class="swatch" style="background:#FF7F50"></span> #FF7F50 |
| CORNFLOWERBLUE | EGERGB(0x64, 0x95, 0xED) | <span class="swatch" style="background:#6495ED"></span> #6495ED |
| CORNSILK | EGERGB(0xFF, 0xF8, 0xDC) | <span class="swatch" style="background:#FFF8DC"></span> #FFF8DC |
| CRIMSON | EGERGB(0xDC, 0x14, 0x3C) | <span class="swatch" style="background:#DC143C"></span> #DC143C |
| CYAN | EGERGB(0x00, 0xFF, 0xFF) | <span class="swatch" style="background:#00FFFF"></span> #00FFFF |
| DARKBLUE | EGERGB(0x00, 0x00, 0x8B) | <span class="swatch" style="background:#00008B"></span> #00008B |
| DARKCYAN | EGERGB(0x00, 0x8B, 0x8B) | <span class="swatch" style="background:#008B8B"></span> #008B8B |
| DARKGOLDENROD | EGERGB(0xB8, 0x86, 0x0B) | <span class="swatch" style="background:#B8860B"></span> #B8860B |
| DARKGRAY | EGERGB(0xA9, 0xA9, 0xA9) | <span class="swatch" style="background:#A9A9A9"></span> #A9A9A9 |
| DARKGREEN | EGERGB(0x00, 0x64, 0x00) | <span class="swatch" style="background:#006400"></span> #006400 |
| DARKKHAKI | EGERGB(0xBD, 0xB7, 0x6B) | <span class="swatch" style="background:#BDB76B"></span> #BDB76B |
| DARKMAGENTA | EGERGB(0x8B, 0x00, 0x8B) | <span class="swatch" style="background:#8B008B"></span> #8B008B |
| DARKOLIVEGREEN | EGERGB(0x55, 0x6B, 0x2F) | <span class="swatch" style="background:#556B2F"></span> #556B2F |
| DARKORANGE | EGERGB(0xFF, 0x8C, 0x00) | <span class="swatch" style="background:#FF8C00"></span> #FF8C00 |
| DARKORCHID | EGERGB(0x99, 0x32, 0xCC) | <span class="swatch" style="background:#9932CC"></span> #9932CC |
| DARKRED | EGERGB(0x8B, 0x00, 0x00) | <span class="swatch" style="background:#8B0000"></span> #8B0000 |
| DARKSALMON | EGERGB(0xE9, 0x96, 0x7A) | <span class="swatch" style="background:#E9967A"></span> #E9967A |
| DARKSEAGREEN | EGERGB(0x8F, 0xBC, 0x8F) | <span class="swatch" style="background:#8FBC8F"></span> #8FBC8F |
| DARKSLATEBLUE | EGERGB(0x48, 0x3D, 0x8B) | <span class="swatch" style="background:#483D8B"></span> #483D8B |
| DARKSLATEGRAY | EGERGB(0x2F, 0x4F, 0x4F) | <span class="swatch" style="background:#2F4F4F"></span> #2F4F4F |
| DARKTURQUOISE | EGERGB(0x00, 0xCE, 0xD1) | <span class="swatch" style="background:#00CED1"></span> #00CED1 |
| DARKVIOLET | EGERGB(0x94, 0x00, 0xD3) | <span class="swatch" style="background:#9400D3"></span> #9400D3 |
| DEEPPINK | EGERGB(0xFF, 0x14, 0x93) | <span class="swatch" style="background:#FF1493"></span> #FF1493 |
| DEEPSKYBLUE | EGERGB(0x00, 0xBF, 0xFF) | <span class="swatch" style="background:#00BFFF"></span> #00BFFF |
| DIMGRAY | EGERGB(0x69, 0x69, 0x69) | <span class="swatch" style="background:#696969"></span> #696969 |
| DODGERBLUE | EGERGB(0x1E, 0x90, 0xFF) | <span class="swatch" style="background:#1E90FF"></span> #1E90FF |
| FIREBRICK | EGERGB(0xB2, 0x22, 0x22) | <span class="swatch" style="background:#B22222"></span> #B22222 |
| FLORALWHITE | EGERGB(0xFF, 0xFA, 0xF0) | <span class="swatch" style="background:#FFFAF0"></span> #FFFAF0 |
| FORESTGREEN | EGERGB(0x22, 0x8B, 0x22) | <span class="swatch" style="background:#228B22"></span> #228B22 |
| FUCHSIA | EGERGB(0xFF, 0x00, 0xFF) | <span class="swatch" style="background:#FF00FF"></span> #FF00FF |
| GAINSBORO | EGERGB(0xDC, 0xDC, 0xDC) | <span class="swatch" style="background:#DCDCDC"></span> #DCDCDC |
| GHOSTWHITE | EGERGB(0xF8, 0xF8, 0xFF) | <span class="swatch" style="background:#F8F8FF"></span> #F8F8FF |
| GOLD | EGERGB(0xFF, 0xD7, 0x00) | <span class="swatch" style="background:#FFD700"></span> #FFD700 |
| GOLDENROD | EGERGB(0xDA, 0xA5, 0x20) | <span class="swatch" style="background:#DAA520"></span> #DAA520 |
| GRAY | EGERGB(0x80, 0x80, 0x80) | <span class="swatch" style="background:#808080"></span> #808080 |
| GREEN | EGERGB(0x00, 0x80, 0x00) | <span class="swatch" style="background:#008000"></span> #008000 |
| GREENYELLOW | EGERGB(0xAD, 0xFF, 0x2F) | <span class="swatch" style="background:#ADFF2F"></span> #ADFF2F |
| HONEYDEW | EGERGB(0xF0, 0xFF, 0xF0) | <span class="swatch" style="background:#F0FFF0"></span> #F0FFF0 |
| HOTPINK | EGERGB(0xFF, 0x69, 0xB4) | <span class="swatch" style="background:#FF69B4"></span> #FF69B4 |
| INDIANRED | EGERGB(0xCD, 0x5C, 0x5C) | <span class="swatch" style="background:#CD5C5C"></span> #CD5C5C |
| INDIGO | EGERGB(0x4B, 0x00, 0x82) | <span class="swatch" style="background:#4B0082"></span> #4B0082 |
| IVORY | EGERGB(0xFF, 0xFF, 0xF0) | <span class="swatch" style="background:#FFFFF0"></span> #FFFFF0 |
| KHAKI | EGERGB(0xF0, 0xE6, 0x8C) | <span class="swatch" style="background:#F0E68C"></span> #F0E68C |
| LAVENDER | EGERGB(0xE6, 0xE6, 0xFA) | <span class="swatch" style="background:#E6E6FA"></span> #E6E6FA |
| LAVENDERBLUSH | EGERGB(0xFF, 0xF0, 0xF5) | <span class="swatch" style="background:#FFF0F5"></span> #FFF0F5 |
| LAWNGREEN | EGERGB(0x7C, 0xFC, 0x00) | <span class="swatch" style="background:#7CFC00"></span> #7CFC00 |
| LEMONCHIFFON | EGERGB(0xFF, 0xFA, 0xCD) | <span class="swatch" style="background:#FFFACD"></span> #FFFACD |
| LIGHTBLUE | EGERGB(0xAD, 0xD8, 0xE6) | <span class="swatch" style="background:#ADD8E6"></span> #ADD8E6 |
| LIGHTCORAL | EGERGB(0xF0, 0x80, 0x80) | <span class="swatch" style="background:#F08080"></span> #F08080 |
| LIGHTCYAN | EGERGB(0xE0, 0xFF, 0xFF) | <span class="swatch" style="background:#E0FFFF"></span> #E0FFFF |
| LIGHTGOLDENRODYELLOW | EGERGB(0xFA, 0xFA, 0xD2) | <span class="swatch" style="background:#FAFAD2"></span> #FAFAD2 |
| LIGHTGRAY | EGERGB(0xD3, 0xD3, 0xD3) | <span class="swatch" style="background:#D3D3D3"></span> #D3D3D3 |
| LIGHTGREEN | EGERGB(0x90, 0xEE, 0x90) | <span class="swatch" style="background:#90EE90"></span> #90EE90 |
| LIGHTPINK | EGERGB(0xFF, 0xB6, 0xC1) | <span class="swatch" style="background:#FFB6C1"></span> #FFB6C1 |
| LIGHTSALMON | EGERGB(0xFF, 0xA0, 0x7A) | <span class="swatch" style="background:#FFA07A"></span> #FFA07A |
| LIGHTSEAGREEN | EGERGB(0x20, 0xB2, 0xAA) | <span class="swatch" style="background:#20B2AA"></span> #20B2AA |
| LIGHTSKYBLUE | EGERGB(0x87, 0xCE, 0xFA) | <span class="swatch" style="background:#87CEFA"></span> #87CEFA |
| LIGHTSLATEGRAY | EGERGB(0x77, 0x88, 0x99) | <span class="swatch" style="background:#778899"></span> #778899 |
| LIGHTSTEELBLUE | EGERGB(0xB0, 0xC4, 0xDE) | <span class="swatch" style="background:#B0C4DE"></span> #B0C4DE |
| LIGHTYELLOW | EGERGB(0xFF, 0xFF, 0xE0) | <span class="swatch" style="background:#FFFFE0"></span> #FFFFE0 |
| LIGHTRED | EGERGB(0xFC, 0x54, 0x54) | <span class="swatch" style="background:#FC5454"></span> #FC5454 |
| LIGHTMAGENTA | EGERGB(0xFC, 0x54, 0xFC) | <span class="swatch" style="background:#FC54FC"></span> #FC54FC |
| LIME | EGERGB(0x00, 0xFF, 0x00) | <span class="swatch" style="background:#00FF00"></span> #00FF00 |
| LIMEGREEN | EGERGB(0x32, 0xCD, 0x32) | <span class="swatch" style="background:#32CD32"></span> #32CD32 |
| LINEN | EGERGB(0xFA, 0xF0, 0xE6) | <span class="swatch" style="background:#FAF0E6"></span> #FAF0E6 |
| MAGENTA | EGERGB(0xFF, 0x00, 0xFF) | <span class="swatch" style="background:#FF00FF"></span> #FF00FF |
| MAROON | EGERGB(0x80, 0x00, 0x00) | <span class="swatch" style="background:#800000"></span> #800000 |
| MEDIUMAQUAMARINE | EGERGB(0x66, 0xCD, 0xAA) | <span class="swatch" style="background:#66CDAA"></span> #66CDAA |
| MEDIUMBLUE | EGERGB(0x00, 0x00, 0xCD) | <span class="swatch" style="background:#0000CD"></span> #0000CD |
| MEDIUMORCHID | EGERGB(0xBA, 0x55, 0xD3) | <span class="swatch" style="background:#BA55D3"></span> #BA55D3 |
| MEDIUMPURPLE | EGERGB(0x93, 0x70, 0xDB) | <span class="swatch" style="background:#9370DB"></span> #9370DB |
| MEDIUMSEAGREEN | EGERGB(0x3C, 0xB3, 0x71) | <span class="swatch" style="background:#3CB371"></span> #3CB371 |
| MEDIUMSLATEBLUE | EGERGB(0x7B, 0x68, 0xEE) | <span class="swatch" style="background:#7B68EE"></span> #7B68EE |
| MEDIUMSPRINGGREEN | EGERGB(0x00, 0xFA, 0x9A) | <span class="swatch" style="background:#00FA9A"></span> #00FA9A |
| MEDIUMTURQUOISE | EGERGB(0x48, 0xD1, 0xCC) | <span class="swatch" style="background:#48D1CC"></span> #48D1CC |
| MEDIUMVIOLETRED | EGERGB(0xC7, 0x15, 0x85) | <span class="swatch" style="background:#C71585"></span> #C71585 |
| MIDNIGHTBLUE | EGERGB(0x19, 0x19, 0x70) | <span class="swatch" style="background:#191970"></span> #191970 |
| MINTCREAM | EGERGB(0xF5, 0xFF, 0xFA) | <span class="swatch" style="background:#F5FFFA"></span> #F5FFFA |
| MISTYROSE | EGERGB(0xFF, 0xE4, 0xE1) | <span class="swatch" style="background:#FFE4E1"></span> #FFE4E1 |
| MOCCASIN | EGERGB(0xFF, 0xE4, 0xB5) | <span class="swatch" style="background:#FFE4B5"></span> #FFE4B5 |
| NAVAJOWHITE | EGERGB(0xFF, 0xDE, 0xAD) | <span class="swatch" style="background:#FFDEAD"></span> #FFDEAD |
| NAVY | EGERGB(0x00, 0x00, 0x80) | <span class="swatch" style="background:#000080"></span> #000080 |
| OLDLACE | EGERGB(0xFD, 0xF5, 0xE6) | <span class="swatch" style="background:#FDF5E6"></span> #FDF5E6 |
| OLIVE | EGERGB(0x80, 0x80, 0x00) | <span class="swatch" style="background:#808000"></span> #808000 |
| OLIVEDRAB | EGERGB(0x6B, 0x8E, 0x23) | <span class="swatch" style="background:#6B8E23"></span> #6B8E23 |
| ORANGE | EGERGB(0xFF, 0xA5, 0x00) | <span class="swatch" style="background:#FFA500"></span> #FFA500 |
| ORANGERED | EGERGB(0xFF, 0x45, 0x00) | <span class="swatch" style="background:#FF4500"></span> #FF4500 |
| ORCHID | EGERGB(0xDA, 0x70, 0xD6) | <span class="swatch" style="background:#DA70D6"></span> #DA70D6 |
| PALEGOLDENROD | EGERGB(0xEE, 0xE8, 0xAA) | <span class="swatch" style="background:#EEE8AA"></span> #EEE8AA |
| PALEGREEN | EGERGB(0x98, 0xFB, 0x98) | <span class="swatch" style="background:#98FB98"></span> #98FB98 |
| PALETURQUOISE | EGERGB(0xAF, 0xEE, 0xEE) | <span class="swatch" style="background:#AFEEEE"></span> #AFEEEE |
| PALEVIOLETRED | EGERGB(0xDB, 0x70, 0x93) | <span class="swatch" style="background:#DB7093"></span> #DB7093 |
| PAPAYAWHIP | EGERGB(0xFF, 0xEF, 0xD5) | <span class="swatch" style="background:#FFEFD5"></span> #FFEFD5 |
| PEACHPUFF | EGERGB(0xFF, 0xDA, 0xB9) | <span class="swatch" style="background:#FFDAB9"></span> #FFDAB9 |
| PERU | EGERGB(0xCD, 0x85, 0x3F) | <span class="swatch" style="background:#CD853F"></span> #CD853F |
| PINK | EGERGB(0xFF, 0xC0, 0xCB) | <span class="swatch" style="background:#FFC0CB"></span> #FFC0CB |
| PLUM | EGERGB(0xDD, 0xA0, 0xDD) | <span class="swatch" style="background:#DDA0DD"></span> #DDA0DD |
| POWDERBLUE | EGERGB(0xB0, 0xE0, 0xE6) | <span class="swatch" style="background:#B0E0E6"></span> #B0E0E6 |
| PURPLE | EGERGB(0x80, 0x00, 0x80) | <span class="swatch" style="background:#800080"></span> #800080 |
| RED | EGERGB(0xFF, 0x00, 0x00) | <span class="swatch" style="background:#FF0000"></span> #FF0000 |
| ROSYBROWN | EGERGB(0xBC, 0x8F, 0x8F) | <span class="swatch" style="background:#BC8F8F"></span> #BC8F8F |
| ROYALBLUE | EGERGB(0x41, 0x69, 0xE1) | <span class="swatch" style="background:#4169E1"></span> #4169E1 |
| SADDLEBROWN | EGERGB(0x8B, 0x45, 0x13) | <span class="swatch" style="background:#8B4513"></span> #8B4513 |
| SALMON | EGERGB(0xFA, 0x80, 0x72) | <span class="swatch" style="background:#FA8072"></span> #FA8072 |
| SANDYBROWN | EGERGB(0xF4, 0xA4, 0x60) | <span class="swatch" style="background:#F4A460"></span> #F4A460 |
| SEAGREEN | EGERGB(0x2E, 0x8B, 0x57) | <span class="swatch" style="background:#2E8B57"></span> #2E8B57 |
| SEASHELL | EGERGB(0xFF, 0xF5, 0xEE) | <span class="swatch" style="background:#FFF5EE"></span> #FFF5EE |
| SIENNA | EGERGB(0xA0, 0x52, 0x2D) | <span class="swatch" style="background:#A0522D"></span> #A0522D |
| SILVER | EGERGB(0xC0, 0xC0, 0xC0) | <span class="swatch" style="background:#C0C0C0"></span> #C0C0C0 |
| SKYBLUE | EGERGB(0x87, 0xCE, 0xEB) | <span class="swatch" style="background:#87CEEB"></span> #87CEEB |
| SLATEBLUE | EGERGB(0x6A, 0x5A, 0xCD) | <span class="swatch" style="background:#6A5ACD"></span> #6A5ACD |
| SLATEGRAY | EGERGB(0x70, 0x80, 0x90) | <span class="swatch" style="background:#708090"></span> #708090 |
| SNOW | EGERGB(0xFF, 0xFA, 0xFA) | <span class="swatch" style="background:#FFFAFA"></span> #FFFAFA |
| SPRINGGREEN | EGERGB(0x00, 0xFF, 0x7F) | <span class="swatch" style="background:#00FF7F"></span> #00FF7F |
| STEELBLUE | EGERGB(0x46, 0x82, 0xB4) | <span class="swatch" style="background:#4682B4"></span> #4682B4 |
| TAN | EGERGB(0xD2, 0xB4, 0x8C) | <span class="swatch" style="background:#D2B48C"></span> #D2B48C |
| TEAL | EGERGB(0x00, 0x80, 0x80) | <span class="swatch" style="background:#008080"></span> #008080 |
| THISTLE | EGERGB(0xD8, 0xBF, 0xD8) | <span class="swatch" style="background:#D8BFD8"></span> #D8BFD8 |
| TOMATO | EGERGB(0xFF, 0x63, 0x47) | <span class="swatch" style="background:#FF6347"></span> #FF6347 |
| TURQUOISE | EGERGB(0x40, 0xE0, 0xD0) | <span class="swatch" style="background:#40E0D0"></span> #40E0D0 |
| VIOLET | EGERGB(0xEE, 0x82, 0xEE) | <span class="swatch" style="background:#EE82EE"></span> #EE82EE |
| WHEAT | EGERGB(0xF5, 0xDE, 0xB3) | <span class="swatch" style="background:#F5DEB3"></span> #F5DEB3 |
| WHITE | EGERGB(0xFF, 0xFF, 0xFF) | <span class="swatch" style="background:#FFFFFF"></span> #FFFFFF |
| WHITESMOKE | EGERGB(0xF5, 0xF5, 0xF5) | <span class="swatch" style="background:#F5F5F5"></span> #F5F5F5 |
| YELLOW | EGERGB(0xFF, 0xFF, 0x00) | <span class="swatch" style="background:#FFFF00"></span> #FFFF00 |
| YELLOWGREEN | EGERGB(0x9A, 0xCD, 0x32) | <span class="swatch" style="background:#9ACD32"></span> #9ACD32 |

## 示例代码

以下是部分设置前景色的方法：

```cpp
setcolor(0xFF0000FF);
setcolor(BLUE);
setcolor(EGERGB(0, 0, 255));
setcolor(hsl2rgb(240, 1, 0.5));
```
