# ege_fillpath

:::{container} illustrated

填充路径内部，不绘制边框。用 [setfillcolor](../col/setfillcolor.md) 设置填充颜色。

![左侧只沿闭合路径描边，右侧用相同路径填充内部。](vector-path.svg)

图中右侧只覆盖闭合区域内部。要在填充后勾勒轮廓，可继续调用 [ege_drawpath](ege_drawpath.md)。

:::

## 说明

如果路径没有闭合，则绘制出的填充图形相当于路径闭合(首尾用直线连接)后形成的图形
如果路径边框存在交叉，则存在一个该如何判断哪些部分是区域内部的问题。
[ege_path_setfillmode()](ege_path_setfillmode.md) 可以设置两种不同的路径填充模式，分别采用不同的方式来
进行判断，得到的图形可能并不相同。

## 函数签名

```cpp
void ege_fillpath(const ege_path* path, PIMAGE pimg = NULL);
void ege_fillpath(const ege_path* path, float x, float y, PIMAGE pimg = NULL);
```

## 参数

- `path` 路径
- `x, y` 目标位置的坐标。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
