# ege_path_addrect

:::{container} illustrated

向路径添加一个矩形，形成独立的闭合图形单元。

![矩形左上角为 (x, y)，向右延伸 w，向下延伸 h，右下边界为 (x + w, y + h)。](vector-box.svg)

前两个坐标给出左上角的位置。宽、高决定矩形向右和向下延伸的距离，右下边界用左上角坐标加上宽、高求得。

:::

## 说明

添加的图形为闭合图形，相当于开始一个新的图形单元然后添加图形并将其闭合。
不会自动与上一个图形单元进行连接，也不会闭合上一个图形单元。

## 函数签名

```cpp
void ege_path_addrect(
    ege_path* path,        // 路径
    float x,               // 矩形左上角 x 坐标
    float y,               // 矩形左上角 y 坐标
    float width,           // 矩形宽度
    float height           // 矩形高度
);
```

## 参数

- `path` 路径
- `x, y` 矩形左上角坐标
- `width` 矩形的宽度
- `height` 矩形的高度

## 返回值

无。
