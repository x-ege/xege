# 26.12 离屏参考图与候选版对照

[场景参数与复测命令](../README.md#生成和自动核对) · [任务清单](../../CHECKLIST.md#渲染参考图)

2026-12-26，以 `chore_unittest` 的 `1e7d25e` 场景程序分别链接源码库及 [#403 的 `ege-26.12.0.zip`](../../cmake/README.md#第四批实包记录)（`3a03bff`）。两端使用同一组输入和公开接口。源码库用 Release，独立 SDK 调用方用 C++11、`NDEBUG`。

| 参考图目录 | 运行环境 |
| --- | --- |
| `coregraphics/` | macOS 15.7.9 arm64、AppleClang 17、Core Graphics、Core Text |
| `cairo/` | Debian 12 x86_64 无窗口虚拟机、GCC 12.2、Cairo 1.16.0 |

每个后端分别核对。源码版实际图为 `test-artifacts/Release/visual.<场景>/<场景>.actual.png`。独立 SDK 版在另一目录输出同名文件。两个版本在同一平台生成的 PNG 逐字节相同，以下差异数同时适用于两版。Windows x64 只完成交叉链接，尚无 GDI 参考图。

首次建图按 1:1 查看，另核对宽高及逐点解码的 8 位 RGB。一个或多个通道不同均计为一个差异点。通过手算与画面复核的场景取源码版输出。涉及已知绘制错误的场景用下文的独立几何方法制作参考图，正式测试始终调用原始公开接口。重建时在构建目录中另存并复核，不能直接用候选图替换已有参考图。

## 透明混合

320×208 · [Core Graphics](coregraphics/alpha.png) · [Cairo](cairo/alpha.png) · `visual.alpha`

已复核非预乘和预乘两列。四条色带内共 30,720 个像素与手算 RGB 一致，透明端保留纯蓝，无黑边或重复预乘。两平台各自与候选图相差 0 点，均通过。
