# setlinejoin

:::{container} illustrated

设置两段线相接时的转角形状。图中三条折线的夹角和线宽相同，只有外侧转角分别呈尖角、斜角和圆角。

![相同折线的三种外角，MITER 保留尖角，BEVEL 截成斜角，ROUND 用圆弧连接](classic-joins.svg)

尖角超过 `miterLimit` 规定的比例时会被截断。可用 [getlinejoin](getlinejoin.md) 读取样式和上限。

:::

## 函数签名

```cpp
void setlinejoin(
    line_join_type linejoin,   // 线条连接处样式
    PIMAGE pimg = NULL
);

void setlinejoin(
    line_join_type linejoin,    // 线条连接处样式
    float          miterLimit,  // 尖角长度上限
    PIMAGE         pimg = NULL
);
```

## 参数

线条连接处样式，可以是以下值：

| 值 | 含义 |
| --- | --- |
| LINEJOIN_MITER | 尖角（默认） |
| LINEJOIN_BEVEL | 斜角 |
| LINEJOIN_ROUND | 圆角 |

- `linejoin` 线条连接处样式

- `miterLimit` 尖角长度上限，允许的最大尖角长度与笔划宽度的比率，最小值为 1.0f。(内部默认设置为 10.0f) 当两条线之间的角度较小时，斜线长度可能很大。因此设置上限，当尖角过长时，在尖端处以斜角截断。

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
