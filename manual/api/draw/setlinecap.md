# setlinecap

:::{container} illustrated

设置线条两端的形状。图中各线段的起点和终点分别沿两条虚线对齐，平直线帽止于端点，方形和圆形线帽会在端点外再延伸半个线宽。

![起止点用虚线标记，平直线帽止于端点，方形和圆形线帽向外延伸半个线宽](classic-caps.svg)

用 [getlinecap](getlinecap.md) 读取两端的设置。折线转角的形状由 [setlinejoin](setlinejoin.md) 控制。

:::

## 说明

高级绘图函数可以单独控制线条头部和尾部线帽，而普通绘图函数只能将
两端设置为同样的线帽（设置的两端线帽不相同时，与头部线帽一致）。

## 函数签名

```cpp
void setlinecap(
    line_cap_type linecap,   // 线条两端线帽样式
    PIMAGE pimg = NULL
);

void setlinecap(
    line_cap_type startCap,  // 线条头部线帽样式
    line_cap_type endCap,    // 线条尾部线帽样式
    PIMAGE pimg = NULL
);
```

## 参数

线帽样式，可以是以下值：

| 值 | 含义 |
| --- | --- |
| LINECAP_FLAT | 平直线帽（默认） |
| LINECAP_SQUARE | 方形线帽 |
| LINECAP_ROUND | 圆形线帽 |

- `linecap` 线条两端线帽样式。

- `startCap` 线条头部线帽样式。

- `endCap` 线条尾部线帽样式。

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

[环形进度条](ege_arc.md#示例代码)用圆形线帽收尾。将 `LINECAP_ROUND` 改成 `LINECAP_FLAT`，观察三段圆弧的端点。
