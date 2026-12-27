# 照片模糊与马赛克

:::{container} illustrated

沿着鹦鹉的羽毛往下看。上方保留了清晰的纹理，中间把相邻像素的颜色混合在一起，下方每个方块只取中心点的颜色。

![两条斜线将鹦鹉照片分成原图、模糊和马赛克三段](../_static/examples/filters.webp)

**运行前**　[下载 lorikeet.jpg](lorikeet.jpg)，放到程序的工作目录。示例按照片原有的 720 × 450 像素读取。

:::

## 示例代码

[下载 filters.cpp](filters.cpp)

```{literalinclude} filters.cpp
:language: cpp
```

## 运行与调整

按[安装与配置](../setup/index.md)编译程序。从终端运行时，先进入照片所在的目录。使用 IDE 时，检查运行配置中的工作目录。按任意键退出。

- 用 [ege_drawimage](../api/draw/ege_drawimage.md) 把宽、高分别缩到三分之一，再做 [imagefilter_blurring](../api/img/imagefilter_blurring.md)。把循环次数从 `12` 改为 `3`，观察羽毛和天空交界处的变化。
- 用 [getbuffer](../api/img/getbuffer.md) 读取模糊图中每个方块的中心像素。把 `block` 从 `30` 改成 `15`，看看马赛克能保留多少细节。

[彩虹吸蜜鹦鹉](https://commons.wikimedia.org/wiki/File:Rainbow_Lorikeet2022.jpg)由 Shea Walsh 拍摄。原图、裁切缩放后的照片和滤镜效果图均采用 [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/)。
