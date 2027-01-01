# setinitmode

:::{container} illustrated

在首次调用 [initgraph](initgraph.md) 前预设窗口模式和初始位置。图中以屏幕左上角为原点，传入 `x = 100`、`y = 50`，将窗口左上角放在向右 100、向下 50 像素的位置。

![从屏幕左上角向右 100 像素、向下 50 像素，定位窗口左上角](env-position.svg)

窗口创建后要重新定位，用 [movewindow](movewindow.md)。绘图区的宽和高由 `initgraph` 的前两个参数指定。

:::

## 函数签名

```cpp
void setinitmode(initmode_flag mode, int x = CW_USEDEFAULT, int y = CW_USEDEFAULT);
void setinitmode(int mode, int x = CW_USEDEFAULT, int y = CW_USEDEFAULT);
```

## 参数

- `mode` 见 [initgraph 的初始化模式](initgraph.md)。两参数 `initgraph` 可能额外加入启动动画标志。三参数形式会使用显式传入的模式。
- `x`、`y` 窗口左上角的屏幕坐标，默认交给系统决定。原生后端需同时指定两个坐标。

## 返回值

无。可用 `getinitmode()` 读取当前模式。

## 示例代码

```cpp
setinitmode(INIT_DEFAULT, 100, 50);
initgraph(640, 480, INIT_DEFAULT);
```
