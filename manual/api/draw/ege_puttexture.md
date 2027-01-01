# ege_puttexture

:::{container} illustrated

在目标区域绘制纹理。源图像需要先用 [ege_gentexture](ege_gentexture.md) 生成纹理。

![左侧虚线框选出源纹理的一部分，右侧将这部分放大到目标矩形。](vector-crop.svg)

指定 `src` 和 `dest` 时，只将源矩形中的内容映射到目标矩形。图中目标宽高都是源区域的两倍。

:::

## 函数签名

```cpp
void ege_puttexture(
    PCIMAGE imgSrc, float x, float y, float w, float h, PIMAGE pimg = NULL);
void ege_puttexture(PCIMAGE imgSrc, ege_rect dest, PIMAGE pimg = NULL);
void ege_puttexture(PCIMAGE imgSrc, ege_rect dest, ege_rect src, PIMAGE pimg = NULL);
```

## 参数

- `x, y, w, h` 目标区域左上角和宽高。
- `imgSrc` 纹理图像（由 ege_gentexture() 生成)
- `dest` 绘制对象区域
- `src` 纹理图像区域
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
