# ege_transform_translate

:::{container} illustrated

将坐标系沿 x 轴平移 `x` 个像素，沿 y 轴平移 `y` 个像素。

![点 P 从 (30, 20) 移到 (90, 50)，向右 60，向下 30。](vector-translate.svg)

从默认坐标系开始，向右平移 60、向下平移 30。此后绘制在局部坐标 `(30, 20)` 的点会出现在 `(90, 50)`。

:::

## 函数签名

```cpp
// 平移坐标轴
void ege_transform_translate(
    float x,              //X轴平移的距离（单位为像素）
    float y,              //Y轴平移的距离（单位为像素）
    PIMAGE pimg = NULL  //目标图像指针，NULL表示绘制到屏幕
);
```

## 参数

（详见函数原型内的注释）

## 返回值

无。

## 示例代码

下面的代码将图片 img 围绕中心点缩放 1.5 倍并顺时针旋转 45 度后，绘制到屏幕中心：

```cpp
ege_transform_matrix m;
//保存旧的坐标变换矩阵
ege_get_transform(&m);
ege_transform_reset(); // 重置坐标变换
ege_transform_translate(getwidth()/2.0f,getheight()/2.0f); //平移到屏幕中心
ege_transform_scale(1.5f, 1.5f); // 缩放 1.5 倍（以屏幕中心为基准）
ege_transform_rotate(45.0f); // 顺时针旋转 45 度
ege_transform_translate(-getwidth(img)/2.0f, -getheight(img)/2.0f); // 平移图片img中心
ege_drawimage(img, 0, 0);
//恢复原有坐标变换
ege_set_transform(&m);
```

[旋转的花瓣](ege_transform_rotate.md#示例代码)先把原点移到花心，再以这个新原点为中心逐片旋转。
