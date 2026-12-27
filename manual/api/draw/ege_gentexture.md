# ege_gentexture

:::{container} illustrated

为图像生成或销毁附加纹理。`gen` 为 `true` 时生成，为 `false` 时销毁已有纹理。

![左侧是放大后的纹理单元，右侧将它水平重复四次、垂直重复三次。](vector-tile.svg)

生成的纹理可以交给 [ege_setpattern_texture](ege_setpattern_texture.md) 重复填充图形，也可以用 [ege_puttexture](ege_puttexture.md) 绘制到指定位置。

:::

## 函数签名

```cpp
void ege_gentexture(
    bool gen,
    PIMAGE pimg = NULL
);
```

## 参数

gen:
是否生成纹理图像。true 表示生成纹理图像。false 表示不生成纹理图像，如果已经生成，则进行销毁。

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

[几何拼花](ege_setpattern_texture.md#示例代码)先在小图上画出图案，再从这张图生成纹理并铺满整个窗口。
