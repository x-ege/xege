# ege_setalpha

:::{container} illustrated

用同一个 Alpha 值替换图像中每个像素的 Alpha，保留原来的红、绿、蓝分量。

![白底上的蓝色方块，混合权重依次为 0、128、255，分别显示为白色、浅蓝色和原蓝色](color-mix.svg)

图中将同一块蓝色图像分别设为 `0`、`128`、`255`，再按普通 ARGB 格式[混入白底](../img/putimage_alphablend.md)。即使原先完全透明的像素也会被改写。

:::

## 函数签名

```cpp
void ege_setalpha(int alpha, PIMAGE pimg = NULL);
```

## 参数

- `alpha` 透明度，取值范围： 0 到 255，0 为完全透明，255 为不透明。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

[交错的光轨](../img/imagefilter_blurring.md#示例代码)每次模糊上一帧后，把整幅图像的 Alpha 恢复为 255。
