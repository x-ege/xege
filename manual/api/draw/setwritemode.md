# setwritemode

设置绘图位操作模式。

## 函数签名

```cpp
void setwritemode(int mode, PIMAGE pimg = NULL);
```

## 参数

- `mode` 二元光栅操作码（即位操作模式），支持全部的 16 种二元光栅操作码，罗列如下：

| 位操作模式 | 描述 |
| --- | --- |
| R2_BLACK | 绘制出的像素颜色 = 黑色 |
| R2_COPYPEN | 绘制出的像素颜色 = 当前颜色（默认） |
| R2_MASKNOTPEN | 绘制出的像素颜色 = 屏幕颜色 AND (NOT 当前颜色) |
| R2_MASKPEN | 绘制出的像素颜色 = 屏幕颜色 AND 当前颜色 |
| R2_MASKPENNOT | 绘制出的像素颜色 = (NOT 屏幕颜色) AND 当前颜色 |
| R2_MERGENOTPEN | 绘制出的像素颜色 = 屏幕颜色 OR (NOT 当前颜色) |
| R2_MERGEPEN | 绘制出的像素颜色 = 屏幕颜色 OR 当前颜色 |
| R2_MERGEPENNOT | 绘制出的像素颜色 = (NOT 屏幕颜色) OR 当前颜色 |
| R2_NOP | 绘制出的像素颜色 = 屏幕颜色 |
| R2_NOT | 绘制出的像素颜色 = NOT 屏幕颜色 |
| R2_NOTCOPYPEN | 绘制出的像素颜色 = NOT 当前颜色 |
| R2_NOTMASKPEN | 绘制出的像素颜色 = NOT (屏幕颜色 AND 当前颜色) |
| R2_NOTMERGEPEN | 绘制出的像素颜色 = NOT (屏幕颜色 OR 当前颜色) |
| R2_NOTXORPEN | 绘制出的像素颜色 = NOT (屏幕颜色 XOR 当前颜色) |
| R2_WHITE | 绘制出的像素颜色 = 白色 |
| R2_XORPEN | 绘制出的像素颜色 = 屏幕颜色 XOR 当前颜色 |

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

注：1. AND / OR / NOT / XOR 为布尔位运算。2. "屏幕颜色"指绘制所经过的屏幕像素点的颜色。3. "当前颜色"是指通过 setcolor 设置的用于当前绘制的颜色。

## 返回值

无。
