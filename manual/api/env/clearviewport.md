# clearviewport

:::{container} illustrated

用背景色清除当前绘图视口内的内容。图中虚线框标出视口范围。清除后，框内的蓝圆消失，框外的绿色方块保留。

![虚线框标出绘图视口。清除视口时只擦掉框内的蓝圆，清除整幅图像时框外的绿色方块也消失](env-clear.svg)

用 [setviewport](setviewport.md) 指定要清除的矩形区域。试着在[清屏示例](cleardevice.md#示例代码)里把第二次 `cleardevice()` 替换成 `clearviewport()`，观察绿色方块是否保留。

:::

## 函数签名

```cpp
void clearviewport(
    PIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
