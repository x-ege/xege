# mousepos

:::{container} illustrated

获取当前鼠标坐标。以窗口绘图区的左上角为原点，横坐标向右增大，纵坐标向下增大。

![在 640 × 480 窗口的中心按下左键，指针坐标为 (320, 240)](../../tutorial/mouse-position.svg)

当指针停在图中位置时，调用 `mousepos(&x, &y)` 会把 `320` 写入 `x`，把 `240` 写入 `y`。

:::

## 函数签名

```cpp
int mousepos(int *x, int *y);
```

## 参数

- `x` 用来接收横坐标
- `y` 用来接收纵坐标

## 返回值

0

## 示例代码

```cpp
if (keystate(key_mouse_l)) { // 鼠标左键按下了
    //获取鼠标当前位置坐标，放在变量mouse_x和mouse_y中
    int mouse_x,mouse_y;
    mousepos(&mouse_x,&mouse_y);
    //在鼠标当前位置画一个半径为100的圆
    circle(mouse_x, mouse_y, 100);
}
```
