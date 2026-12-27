# movewindow

:::{container} illustrated

`movewindow(100, 50)` 将已有窗口的左上角移到距屏幕左边 100 像素、上边 50 像素的位置。

![从屏幕左上角向右 100 像素、向下 50 像素，定位窗口左上角](env-position.svg)

要在创建窗口时指定初始位置，用 [setinitmode](setinitmode.md)。要调整绘图区的尺寸，用 [resizewindow](resizewindow.md)。

:::

## 函数签名

```cpp
void movewindow(
    int x,
    int y,
    bool redraw = true
);
```

## 参数

- `x` 窗口左上角在屏幕上的横坐标。
- `y` 窗口左上角在屏幕上的纵坐标。
- `redraw` 是否要重绘窗口，默认为 true

## 返回值

无。
