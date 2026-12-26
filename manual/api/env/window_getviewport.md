# window_getviewport

获取当前窗口可见区域。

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
