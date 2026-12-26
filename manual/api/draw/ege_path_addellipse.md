# ege_path_addellipse

往路径中添加一个椭圆。

## 说明

添加的图形为闭合图形，相当于开始一个新的图形单元然后添加图形并将其闭合。
不会自动与上一个图形单元进行连接，也不会闭合上一个图形单元。

## 函数签名

```cpp
void ege_path_addellipse(
    ege_path* path,        // 路径
    float x,               // 包围矩形的左上角 x 坐标
    float y,               // 包围矩形的左上角 y 坐标
    float width,           // 包围矩形的宽度
    float height           // 包围矩形的高度
);
```

## 参数

- `path` 路径
- `x, y` 包围矩形的左上角坐标
- `width` 包围矩形的宽度
- `height` 包围矩形的高度

## 返回值

无。
