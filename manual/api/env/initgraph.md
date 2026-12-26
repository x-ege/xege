# initgraph

创建图形窗口并初始化绘图环境。想在不同构建配置下都直接显示绘图区，请显式传入 `INIT_DEFAULT`。

## 函数签名

```cpp
void initgraph(int width, int height);
void initgraph(int width, int height, initmode_flag mode);
void initgraph(int width, int height, int mode);
void initgraph(int* graphdriver, int* graphmode, const char* pathtodriver);
```

最后一个重载用于兼容 Borland C++ 的调用方式。新代码建议直接指定宽度和高度。

## 参数

| 参数 | 说明 |
| --- | --- |
| `width`、`height` | 绘图区的宽和高，单位为像素。首次创建时，`-1` 表示采用对应方向的桌面尺寸。Windows 已绑定父窗口时使用父窗口客户区尺寸。 |
| `mode` | 初始化标志，可以用按位或运算符 `\|` 组合。整数重载会将值转换为 `initmode_flag`。 |
| `graphdriver`、`graphmode` | 兼容接口的图形驱动和模式指针，须指向有效的整数。 |
| `pathtodriver` | 兼容接口保留的驱动路径参数。 |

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

两参数重载读取 `getinitmode()`，初始值为 `INIT_DEFAULT`。可以用 [setinitmode](setinitmode.md) 预设模式和窗口位置。

- 未定义 `NDEBUG`，或定义了 `DEBUG`、`_DEBUG` 中任意一个时，直接使用当前模式。
- 定义了 `NDEBUG` 且没有定义 `DEBUG` 和 `_DEBUG` 时，额外加入 `INIT_WITHLOGO`。预先调用 `setinitmode` 也会经过这一步。

当前分支中，[closegraph](closegraph.md) 隐藏窗口。再次调用 `initgraph` 时，若绘图环境仍已初始化，会调整窗口大小、显示并刷新窗口。不要依赖这一步重新创建窗口或更换边框样式。

## 返回值

无。`is_run()` 用于检查退出状态。

## 示例代码

下面的循环在用户关闭窗口时结束。`delay_fps` 用于控制刷新频率。

```cpp
#include <graphics.h>

int main()
{
    initgraph(640, 480, INIT_ANIMATION);
    setlinecolor(WHITE);
    circle(320, 240, 96);
    while (is_run()) {
        delay_fps(60);
    }
    closegraph();
    return 0;
}
```
