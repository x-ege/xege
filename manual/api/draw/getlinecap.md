# getlinecap

:::{container} illustrated

读取线条端点的线帽样式。直接调用 `getlinecap()` 返回起点样式。传入两个变量的地址，可以分别取得起点和终点的设置。

![起止点用虚线标记，平直线帽止于端点，方形和圆形线帽向外延伸半个线宽](classic-caps.svg)

图中虚线标记端点坐标。用 [setlinecap](setlinecap.md) 可改变笔画在端点处的形状。

:::

## 说明

高级绘图函数可以单独控制线条头部和尾部线帽，而普通绘图函数只能将
两端设置为同样的线帽。

线帽样式，可以是以下值：

| 值 | 含义 |
| --- | --- |
| LINECAP_FLAT | 平直线帽（默认） |
| LINECAP_SQUARE | 方形线帽 |
| LINECAP_ROUND | 圆形线帽 |

## 函数签名

```cpp
void getlinecap(line_cap_type* startCap, line_cap_type* endCap, PCIMAGE pimg = NULL);
line_cap_type getlinecap(PCIMAGE pimg = NULL);
```

## 参数

- `startCap` line_cap_type 型变量地址，用于返回线条头部线帽样式。
- `endCap` line_cap_type 型变量地址，用于返回线条尾部线帽样式。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

线条头部线帽样式
