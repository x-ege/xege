# ege_transform_reset

:::{container} illustrated

清除当前坐标变换，使后续绘图使用初始坐标系。

![先保存坐标变换，再临时旋转坐标系，最后恢复，第三次绘图与第一次方向相同。](vector-restore.svg)

图中保存的是初始坐标系，因此重置后也会得到朝右的箭头。若要回到某个自定义坐标系，应改用 [ege_set_transform](ege_set_transform.md)。

:::

## 函数签名

```cpp
// 重置坐标变换
void ege_transform_reset(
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

[旋转的花瓣](ege_transform_rotate.md#示例代码)每帧在画完花瓣后重置坐标系，再用窗口坐标画花心。
