# ege_transform_rotate

:::{container} illustrated

按 `angle` 指定的角度旋转坐标系。角度为正时顺时针旋转，单位为度。

![以原点为中心顺时针旋转 90°，原先向右的箭头变成向下。](vector-rotation.svg)

在默认坐标系中，向右的方向顺时针旋转 90° 后指向下方。若要绕图形中心旋转，可配合 [ege_transform_translate](ege_transform_translate.md) 移动原点。

:::

## 函数签名

```cpp
// 旋转坐标轴
void ege_transform_rotate(
    float angle,              // 要旋转的角度
    PIMAGE pimg = NULL  //目标图像指针，NULL表示绘制到屏幕
);
```

## 参数

（详见函数原型内的注释）
备注：该函数一般与ege_transform_translate（平移坐标轴）配合使用。

## 返回值

无。

## 示例代码

:::{container} example-output

<video controls muted playsinline preload="none" aria-label="十二片薄荷绿花瓣绕黄色花心顺时针旋转" poster="../../_static/examples/petals.webp" src="../../_static/examples/petals.mp4"></video>

**旋转的花瓣**
先把原点移到花心，再把一圈分成 12 份。每帧结束前用 [ege_transform_reset](ege_transform_reset.md) 恢复坐标系。把转速从每秒 15° 改成 −15°，花朵就会反向旋转。

:::

[下载 petals.cpp](../../demo/petals.cpp)

```{literalinclude} ../../demo/petals.cpp
:language: cpp
```

### 组合旋转和缩放

下面的片段假定已加载图像 `img`。保存当前变换，绘制后还原，让后续绘图继续使用原坐标系。

```cpp
ege_transform_matrix m;
ege_get_transform(&m);
ege_transform_reset();
ege_transform_translate(getwidth() / 2.0f, getheight() / 2.0f);
ege_transform_scale(1.5f, 1.5f);
ege_transform_rotate(45.0f);
ege_transform_translate(-getwidth(img) / 2.0f, -getheight(img) / 2.0f);
ege_drawimage(img, 0, 0);
ege_set_transform(&m);
```
