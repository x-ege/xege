# ege_drawpath

:::{container} illustrated

绘制路径的轮廓。用 [setcolor](../col/setcolor.md) 或 [setlinecolor](../col/setlinecolor.md) 设置线条颜色。

![左侧只沿闭合路径描边，右侧用相同路径填充内部。](vector-path.svg)

左图只绘制轮廓。要同时画出内部和边框，先用 [ege_fillpath](ege_fillpath.md) 填充，再沿原路径描边。

:::

## 函数签名

```cpp
void ege_drawpath(const ege_path* path, PIMAGE pimg = NULL);
void ege_drawpath(const ege_path* path, float x, float y, PIMAGE pimg = NULL);
```

## 参数

- `path` 路径
- `x, y` 目标位置的坐标。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
