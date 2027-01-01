# 快速开始

![从窗口左上角向右 160 像素、向下 100 像素找到圆心，再画一个半径为 64 像素的圆](coordinates.svg)

用 EGE（Easy Graphics Engine）创建第一个 C++ 绘图窗口，然后在窗口中央画一个蓝色实心圆。

## 创建第一个窗口

先按[安装与配置](../setup/index.md)设置头文件和链接库。新建 `main.cpp`，复制下面的代码，编译后运行。

```{literalinclude} main.cpp
:language: cpp
```

[下载 main.cpp](main.cpp)

## 看懂画面

运行后，白色窗口中央会出现一个蓝色实心圆。按任意键退出。

![窗口中半径为 64 像素的蓝色圆，圆心在 (160, 100)](circle.svg)

1. [initgraph](../api/env/initgraph.md) 打开 320 × 200 的绘图区。左上角是 `(0, 0)`，向右为 x 正方向，向下为 y 正方向。
2. [setbkcolor](../api/col/setbkcolor.md) 设置背景色，[cleardevice](../api/env/cleardevice.md) 用背景色清空画面。
3. [setfillcolor](../api/col/setfillcolor.md) 设置填充色。[solidcircle](../api/draw/solidcircle.md) 的前三个参数分别为圆心的 x、y 坐标和半径。
4. [getch](../api/input/getch.md) 等待按键。[closegraph](../api/env/closegraph.md) 隐藏窗口，随后 `main` 返回。

## 试一试

把半径 `64` 改为 `32`，或换成 `setfillcolor(ORANGE)` 再运行。要画空心圆，请配合 [setlinecolor](../api/col/setlinecolor.md) 和 [circle](../api/draw/circle.md)。

接下来可以按顺序学习[入门教程](../tutorial/index.md)，也可以从 [API 参考](../api/index.md) 按分类查询接口。

EGE 沿用了许多 BGI 接口的命名习惯。移植旧程序时，请逐一核对参数。
