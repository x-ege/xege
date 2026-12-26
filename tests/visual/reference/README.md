# 26.12 离屏参考图与候选版对照

[场景参数与复测命令](../README.md#生成和自动核对) · [任务清单](../../CHECKLIST.md#渲染参考图)

2026-12-26，以 `chore_unittest` 的 `1e7d25e` 场景程序分别链接源码库及 [#403 的 `ege-26.12.0.zip`](../../cmake/README.md#第四批实包记录)（`3a03bff`）。两端使用同一组输入和公开接口。源码库使用 Release，两个版本的场景程序均以 C++17 和 `NDEBUG` 复核。

| 参考图目录 | 运行环境 |
| --- | --- |
| `coregraphics/` | macOS 15.7.9 arm64、AppleClang 17、Core Graphics、Core Text |
| `cairo/` | Debian 12 x86_64 无窗口虚拟机、GCC 12.2、Cairo 1.16.0 |

每个后端分别核对。源码版实际图为 `test-artifacts/Release/visual.<场景>/<场景>.actual.png`。独立 SDK 版在另一目录输出同名文件。两个版本在同一平台生成的 PNG 逐字节相同，以下差异数同时适用于两版。Windows x64 只完成交叉链接，尚无 GDI 参考图。

首次建图按 1:1 查看，另核对宽高及逐点解码的 8 位 RGB。一个或多个通道不同均计为一个差异点。通过手算与画面复核的场景取源码版输出。涉及已知绘制错误的场景用下文的独立几何方法制作参考图，正式测试始终调用原始公开接口。重建时在构建目录中另存并复核，不能直接用候选图替换已有参考图。

## 透明混合

320×208 · [Core Graphics](coregraphics/alpha.png) · [Cairo](cairo/alpha.png) · `visual.alpha`

已复核非预乘和预乘两列。四条色带内共 30,720 个像素与手算 RGB 一致，透明端保留纯蓝，无黑边或重复预乘。两平台各自与候选图相差 0 点，均通过。

## 视口裁剪

320×224 · [Core Graphics](coregraphics/clip.png) · [Cairo](cairo/clip.png) · `visual.clip`

两平台均失败。各有 2 点不同，首个为 `(80,39)`，另一个是 `(47,72)`。两点均由 `#141820` 变成 `#ff0000`，最大通道差 235。四条边上的线、填充与内侧红点均匹配。越界汇总和两点检查共 3 处失败。

为隔离 `putpixel` 的裁剪错误，用场景源码的独立副本生成预期图。仅把 8 个逻辑点先与 `[0,224)×[0,144)` 求交，再绘制 4 个内点。其余线段、矩形和边框使用原来的绘制步骤。正式测试仍向 `putpixel` 传入全部 8 点。

## 旋转缩放

384×240 · [Core Graphics](coregraphics/rotate.png) · [Cairo](cairo/rotate.png) · `visual.rotate`

两平台均失败。首个差异在 `(257,16)`，应为蓝色，实际为背景。共 8,141 个 RGB 差异点，最大通道差 255。1 倍旋转在 `x=200` 少一列 48 点，2 倍缩放的外围缺 6,912 点，长方形旋转上下共缺 1,024 点。这 7,984 点仍为背景，自动检查命中其中 7 个远离边界的内点。

参考图保留灰框、刻度、原图和中心。独立副本把旋转调用换成整数格映射，逐个源像素填充目标。源尺寸为 `w×h`，目标中心为 `(cx,cy)`，倍率为 `z`。对 `0 ≤ i,j < z`，源 `(x,y)` 画在 `(cx + (h/2 - y) × z - i, cy + (x - w/2) × z + j)`。不使用待测旋转实现。目标中心落在白色块内，洋红方向标记朝下，长方形上红下绿，内部无缝。

其余 157 点在 2 倍最近邻采样的半像素分界。逐点核对两边颜色都来自同一位置可选的相邻源像素。此处记录取整差异，单独复核，不计入漏绘。

## 路径变换

360×240 · [Core Graphics](coregraphics/path.png) · [Cairo](cairo/path.png) · `visual.path`

两平台各自与候选图相差 0 点，均通过。原图与变换副本各有 1,476 个填充色像素，白色轮廓保留，两个凹口未填色。橙色轮廓位于手算设备包围盒，灰框与视口外背景保持不变。

## 中英文排版

720×360 · [Core Graphics](coregraphics/text.png) · [Cairo](cairo/text.png) · `visual.text`

两平台各自与候选图相差 0 点，离屏复核通过。原尺寸查看三行九格，`原生文字` 与 `EGE 绘图` 的汉字完整，无方框、重叠或意外截断。三列分别按左顶、居中、右底对齐。下方混排样本刻意裁掉左边和上边，区外无残留。

`setfont(24,0,face)`，位图比例 1。macOS 请求 `Heiti SC`，Core Text 解析为 `STHeitiSC-Light 17.0d1e2`，逐字符检查得到非零字形。Debian 的 `fonts-noto-cjk` 版本为 `1:20220127+repack1-1`，`fc-match` 将 `Noto Sans CJK SC` 匹配到 `NotoSansCJK-Regular.ttc` 的 SC Regular。换字体或发生回退时需重新核对，勿跨系统比较字形像素。实机中文输入及高分屏按[文字排版](../../unit/text/README.md#实机验收)另验。
