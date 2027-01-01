# ege_get_transform

:::{container} illustrated

获取图像当前的坐标变换矩阵。

![先保存坐标变换，再临时旋转坐标系，最后恢复，第三次绘图与第一次方向相同。](vector-restore.svg)

图中先保存原矩阵，再旋转坐标系。最后用 [ege_set_transform](ege_set_transform.md) 恢复保存的值，后续绘图就回到原来的方向。

:::

## 函数签名

```cpp
void ege_get_transform(ege_transform_matrix* matrix, PIMAGE pimg = NULL);
```

## 参数

- `matrix` 有效的变换矩阵指针。
- `pimg` 目标图像，默认为当前绘图目标。

备注：该函数通常与ege_set_transform函数配合使用。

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
