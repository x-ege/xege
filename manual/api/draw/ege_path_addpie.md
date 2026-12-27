# ege_path_addpie

:::{container} illustrated

往路径中添加一个饼形。

![同样从右侧起顺时针扫过 90°，左边只描扇形边界，右边填满扇形。](vector-sector.svg)

路径包含弧和两条从弧端点到中心的连线。用 [ege_drawpath](ege_drawpath.md) 描边或用 [ege_fillpath](ege_fillpath.md) 填充。

:::

## 说明

添加的图形为闭合图形，相当于开始一个新的图形单元然后添加图形并将其闭合。
不会自动与上一个图形单元进行连接，也不会闭合上一个图形单元。

## 函数签名

```cpp
void ege_path_addpie(
    ege_path* path,          // 路径
    float x,                 // 包围矩形左上角 x 坐标
    float y,                 // 包围矩形左上角 y 坐标
    float width,             // 包围矩形宽度
    float height,            // 包围矩形高度
    float startAngle,        // 起始角(单位为角度)
    float sweepAngle         // 扫描角(顺时针方向，单位为角度)
);
```

## 参数

- `path` 路径
- `x` 包围矩形左上角 x 坐标
- `y` 包围矩形左上角 y 坐标
- `width` 包围矩形宽度
- `height` 包围矩形高度
- `startAngle` 起始角(单位为角度)
- `sweepAngle` 扫描角(顺时针，单位为角度)

## 返回值

无。
