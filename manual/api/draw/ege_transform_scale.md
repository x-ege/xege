# ege_transform_scale

:::{container} illustrated

分别指定 x 轴和 y 轴的缩放倍数。两个方向比例不同时，圆会变成椭圆。

![以原点为缩放中心，横向放大两倍，纵向比例保持不变，圆变为椭圆。](vector-scale.svg)

图中 `scale_x` 为 2，`scale_y` 为 1。横向半径和圆心到 y 轴的距离都变成原来的两倍。

:::

## 函数签名

```cpp
// 缩放坐标轴
void ege_transform_scale(
    float scale_x,              //X轴缩放倍数
    float scale_y,              //Y轴缩放倍数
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

缩放倍数也可以为负。[镜像叶片](ege_fillpath.md#示例代码)用 `(-1, 1)` 把右叶翻到局部坐标系的 y 轴左侧。
