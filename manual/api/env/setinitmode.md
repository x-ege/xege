# setinitmode

预设图形窗口的初始化模式和初始位置。在首次调用 [initgraph](initgraph.md) 前使用。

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
