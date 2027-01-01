---
api_header: graphics.h
---

# initgraph

:::{container} illustrated

创建图形窗口并初始化绘图环境。前两个参数指定绘图区的宽度和高度，单位是像素。

![宽度为 640、高度为 480 的绘图区，原点位于左上角](../../tutorial/window-size.svg)

例如，`initgraph(640, 480)` 创建的绘图区中，x 坐标从 0 到 639，y 坐标从 0 到 479。参见[第一个图形窗口](../../tutorial/1.md)。

:::

## 函数签名

:::{container} code-group

```{code-block} cpp
:caption: 常用重载

void initgraph(int width, int height);
void initgraph(int width, int height, initmode_flag mode);
void initgraph(int width, int height, int mode);
```

```{code-block} cpp
:caption: BGI 兼容

void initgraph(int* graphdriver, int* graphmode, const char* pathtodriver);
```

:::

:::{tip}
要在调试版和发布版中都跳过启动动画，请调用 `initgraph(640, 480, INIT_DEFAULT)`。
:::

## 参数

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| `width` | `int` | 绘图区宽度，单位为像素。 |
| `height` | `int` | 绘图区高度，单位为像素。 |
| `mode` | `initmode_flag` 或 `int` | 设置[初始化模式](#初始化模式)。可用按位或运算符 `\|` 组合多个标志。 |

传入整数模式时，函数会先将它转换为 `initmode_flag`。首次创建窗口时，`width` 或 `height` 为 `-1` 表示采用对应方向的桌面尺寸。在 Windows 上已绑定父窗口时，使用父窗口的客户区尺寸。

BGI 兼容重载用于移植 Borland C++ 程序。`graphdriver`、`graphmode` 分别指向图形驱动和模式变量，须传入有效的整数指针。`pathtodriver` 为保留的驱动路径参数。

## 初始化模式

| 标志 | 值 | 行为 |
| --- | --- | --- |
| `INIT_DEFAULT` | 0x00 | 普通窗口 |
| `INIT_NOBORDER` | 0x01 | 无边框窗口 |
| `INIT_CHILD` | 0x02 | 仅限 Windows。配合 `INIT_NOBORDER` 和 [attachHWND](../other/attachhwnd.md) 建立子窗口 |
| `INIT_TOPMOST` | 0x04 | 请求窗口置顶，实际效果受系统窗口管理器影响 |
| `INIT_RENDERMANUAL` | 0x08 | 手动刷新，可调用 [flushwindow](flushwindow.md) 显示绘图结果 |
| `INIT_NOFORCEEXIT` | 0x10 | 用户关闭窗口时让程序自行退出。循环应检查 [is_run](is_run.md) 并清理资源 |
| `INIT_UNICODE` | 0x20 | 启用 Unicode 字符消息，等效于 `setunicodecharmessage(true)` |
| `INIT_HIDE` | 0x40 | 初始隐藏窗口，准备好画面后调用 [showwindow](showwindow.md) |
| `INIT_WITHLOGO` | 0x100 | 显示启动动画。同时指定 `INIT_HIDE` 时跳过动画 |
| `INIT_ANIMATION` | 0x18 | 组合 `INIT_RENDERMANUAL` 和 `INIT_NOFORCEEXIT` |

## 默认值与重复调用

省略 `mode` 时，函数会读取 `getinitmode()`，初始值为 `INIT_DEFAULT`。可以用 [setinitmode](setinitmode.md) 预设模式和窗口位置。

- 未定义 `NDEBUG`，或定义了 `DEBUG`、`_DEBUG` 中任意一个时，直接使用当前模式。
- 定义了 `NDEBUG` 且没有定义 `DEBUG` 和 `_DEBUG` 时，额外加入 `INIT_WITHLOGO`。预先调用 `setinitmode` 也会经过这一步。

[closegraph](closegraph.md) 会隐藏窗口。若绘图环境仍已初始化，再次调用 `initgraph` 会调整窗口大小、显示并刷新窗口。不要依赖这一步重新创建窗口或更换边框样式。

## 返回值

无。请用 [is_run](is_run.md) 检查程序是否应继续运行。

(animation-example)=
## 示例代码

“静态绘图”在白色背景上画一个蓝色实心圆，按任意键退出。“动画循环”让圆在窗口中水平往返，用 [delay_fps](../time/delay_fps.md) 控制刷新频率，关闭窗口即可退出。

:::{container} code-group

```{literalinclude} ../../intro/main.cpp
:language: cpp
:caption: 静态绘图
```

```{literalinclude} animation.cpp
:language: cpp
:caption: 动画循环
```

:::

下载源码　[静态绘图](../../intro/main.cpp) · [动画循环](animation.cpp)

<video controls muted playsinline preload="none" aria-label="动画循环中圆心位置和步长的变化" poster="../../_static/circle-motion.svg" src="../../_static/circle-motion.mp4"></video>

圆的半径是 40 像素，因此圆心的横坐标在 40 和 600 之间。每帧移动 4 像素，到达边界时执行 `step = -step`，下一帧就会反向移动。

## 相关接口

- [setinitmode](setinitmode.md)　预设窗口位置与显示模式。
- [resizewindow](resizewindow.md)　调整现有绘图窗口的大小。
- [closegraph](closegraph.md)　隐藏绘图窗口。
