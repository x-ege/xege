# getviewport

:::{container} illustrated

读取 [setviewport](setviewport.md) 设置的绘图边界和裁剪标志。图中左上角为 `(200, 100)`，右下边界为 `(330, 130)`，因此视口宽 130 像素、高 30 像素。

![绘图视口左上角为 (200, 100)，右下边界为 (330, 130)，第二行文字被裁剪](../../tutorial/viewport.svg)

右边界和下边界不包含在视口内。开启裁剪后，第二行文字超出下边界的部分会被裁掉。

:::

## 函数签名

```cpp
void getviewport(
    int* left, int* top, int* right, int* bottom, int* clip = 0, PCIMAGE pimg = NULL);
```

## 参数

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| left | int* | 返回视口区域左边界的 x 坐标 |
| top | int* | 返回视口区域上边界的 y 坐标 |
| right | int* | 返回视口区域右边界的 x 坐标 |
| bottom | int* | 返回视口区域下边界的 y 坐标 |
| clip | int* | 返回视口区域的裁剪标志。返回的值如果为 true，则超出视口区域的绘图将会被裁剪掉。false 则超出部分不做裁剪。 |
| pimg | PCIMAGE | 所获取视口区域信息的目标图像（ NULL 为窗口） |

## 返回值

无。
