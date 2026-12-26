# 绘图环境

用 [initgraph](initgraph.md) 创建窗口，再设置绘图目标、视口和刷新方式。使用 [settarget](settarget.md) 可切换到离屏图像。表中的“—”表示尚未标注最低版本。

## 窗口与生命周期

| 函数 | 说明 | 最低版本 |
| --- | --- | --- |
| [initgraph](initgraph.md) | 创建图形窗口并初始化绘图环境 | — |
| [closegraph](closegraph.md) | 隐藏图形窗口 | — |
| [is_run](is_run.md) | 检查程序是否应继续运行 | — |
| [setinitmode](setinitmode.md) | 设置初始化参数 | — |
| [setcaption](setcaption.md) | 设置窗口标题 | — |
| [seticon](seticon.md) | 设置窗口图标 | 20.08 |
| [movewindow](movewindow.md) | 移动窗口 | 20.08 |
| [resizewindow](resizewindow.md) | 调整窗口大小 | 20.08 |
| [showwindow](showwindow.md) | 显示窗口 | 24.04 |
| [hidewindow](hidewindow.md) | 隐藏窗口 | 24.04 |

## 渲染与刷新

| 函数 | 说明 | 最低版本 |
| --- | --- | --- |
| [cleardevice](cleardevice.md) | 用背景色清空当前绘图目标 | — |
| [setrendermode](setrendermode.md) | 设置窗口渲染模式 | — |
| [flushwindow](flushwindow.md) | 刷新窗口 | 24.04 |

## 绘图目标与绘图页

| 函数 | 说明 | 最低版本 |
| --- | --- | --- |
| [settarget](settarget.md) | 设置当前绘图目标 | — |
| [gettarget](gettarget.md) | 获取当前绘图目标 | — |
| [setactivepage](setactivepage.md) | 设置当前绘图页 | — |
| [setvisualpage](setvisualpage.md) | 设置当前显示页 | — |
| [swappage](swappage.md) | 交换显示页和绘图页 | — |

## 视口与裁剪

| 函数 | 说明 | 最低版本 |
| --- | --- | --- |
| [setviewport](setviewport.md) | 设置当前视口区域 | — |
| [getviewport](getviewport.md) | 获取当前视口区域信息 | — |
| [clearviewport](clearviewport.md) | 清除视口区域内容 | — |
| [window_setviewport](window_setviewport.md) | 设置窗口可见部分 | — |
| [window_getviewport](window_getviewport.md) | 获取当前窗口可见部分 | — |

## 字符编码

| 函数 | 说明 | 最低版本 |
| --- | --- | --- |
| [setcodepage](setcodepage.md) | 设置代码页 | 24.04 |
| [getcodepage](getcodepage.md) | 获取代码页 | 24.04 |
| [setunicodecharmessage](setunicodecharmessage.md) | 设置字符消息是否使用 UTF-16 编码 | 24.04 |
| [getunicodecharmessage](getunicodecharmessage.md) | 判断字符消息是否使用 UTF-16 编码 | 24.04 |

```{toctree}
:hidden:
:glob:

initgraph
closegraph
is_run
setinitmode
*
```
