# getviewport

获取当前视口区域的信息。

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
