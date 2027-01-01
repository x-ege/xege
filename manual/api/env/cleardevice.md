# cleardevice

:::{container} illustrated

用当前背景色填满整个绘图目标。即使已经设置了绘图视口，视口外的图形也会被清除。图中背景为白色，清除后蓝圆和绿色方块都消失。

![虚线框标出绘图视口。清除视口时只擦掉框内的蓝圆，清除整幅图像时框外的绿色方块也消失](env-clear.svg)

只需擦掉虚线框内的图形时，用 [clearviewport](clearviewport.md)。要清空离屏图像，可直接传入图像指针。

:::

## 函数签名

```cpp
void cleardevice(
    PIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

第一次按键会清空整幅图。试着把第二次 `cleardevice()` 换成 [clearviewport()](clearviewport.md)，再按键时，只有视口内的蓝圆会消失。

[下载 clear.cpp](clear.cpp)

```{literalinclude} clear.cpp
:language: cpp
```
