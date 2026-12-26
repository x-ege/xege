# setlinecap

设置线条的线帽样式。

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
