# window_getviewport

:::{container} illustrated

读取 [window_setviewport](window_setviewport.md) 记录的窗口范围。图中左上角为 `(100, 100)`，右下边界为 `(400, 400)`。两组坐标相减得到宽和高，均为 300 像素。

![以 640 × 480 的绘图页为例，记录的窗口范围从 (100, 100) 到右下边界 (400, 400)，宽高均为 300](env-bounds.svg)

要查询绘图目标的视口边界和裁剪标志，用 [getviewport](getviewport.md)。

:::

## 函数签名

```cpp
void window_getviewport(viewporttype * viewport);
void window_getviewport(int* left, int* top, int* right, int* bottom);
```

## 参数

- `viewport` 存放窗口视口信息的结构体指针。
- `left` 返回当前视图的左部 x 坐标。
- `top` 返回当前视图的上部 y 坐标。
- `right` 返回当前视图的右部 x 坐标。
- `bottom` 返回当前视图的下部 y 坐标。

## 返回值

无。
