# getlinejoin

:::{container} illustrated

读取折线转角的连接样式。直接调用 `getlinejoin()` 可区分尖角、斜角和圆角。传入两个变量的地址，还能同时取得尖角长度与线宽的比值上限。

![相同折线的三种外角，MITER 保留尖角，BEVEL 截成斜角，ROUND 用圆弧连接](classic-joins.svg)

用 [setlinejoin](setlinejoin.md) 改变转角，用 [getlinecap](getlinecap.md) 查询线条端点的形状。

:::

## 说明

线条连接处样式，可以是以下值：

| 值 | 含义 |
| --- | --- |
| LINEJOIN_MITER | 尖角（默认） |
| LINEJOIN_BEVEL | 斜角 |
| LINEJOIN_ROUND | 圆角 |

## 函数签名

```cpp
void getlinejoin(line_join_type* linejoin, float* miterLimit, PCIMAGE pimg = NULL);
line_join_type getlinejoin(PCIMAGE pimg = NULL);
```

## 参数

- `linejoin` line_join_type 型变量地址，用于返回所设置的线条连接处样式。
- `miterLimit` float 型变量地址，用于返回设置的尖角长度上限。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

所设置的线条连接处样式
