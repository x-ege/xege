# EGE (Easy Graphics Engine)

[![MSVC Build](https://github.com/x-ege/xege/actions/workflows/msvc-build.yml/badge.svg)](https://github.com/x-ege/xege/actions/workflows/msvc-build.yml)
[![MinGW Windows Build](https://github.com/x-ege/xege/actions/workflows/mingw-windows-build.yml/badge.svg)](https://github.com/x-ege/xege/actions/workflows/mingw-windows-build.yml)
[![MinGW Linux Cross-Compile Build](https://github.com/x-ege/xege/actions/workflows/mingw-crosscompile-build.yml/badge.svg)](https://github.com/x-ege/xege/actions/workflows/mingw-crosscompile-build.yml)
[![macOS Native CoreGraphics Build](https://github.com/x-ege/xege/actions/workflows/macos-native-coregraphics-build.yml/badge.svg)](https://github.com/x-ege/xege/actions/workflows/macos-native-coregraphics-build.yml)
[![Linux Native Cairo Build](https://github.com/x-ege/xege/actions/workflows/linux-native-cairo-build.yml/badge.svg)](https://github.com/x-ege/xege/actions/workflows/linux-native-cairo-build.yml)
[![License](https://img.shields.io/badge/license-LGPL--2.1-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey.svg)](https://github.com/x-ege/xege)

EGE (Easy Graphics Engine) 是一个提供类似 BGI (`graphics.h`) 接口的简易绘图库，
支持 Windows GDI、macOS Core Graphics/AppKit 和 Linux Cairo/Xlib 原生后端，专为 C/C++ 初学者设计。

> 27.01 发布候选承接 26.12 RC1 首次准备的 macOS 和 Linux 原生 SDK，已正式发布的 v25.11
> 不包含这些原生后端。26.12 RC1 已完成三平台的构建、SDK 消费及真实窗口验收；
> 27.01 正式发布前仍须核对最终源码、制品与验收记录的一致性。

## 目录

- [特性](#特性)
- [快速开始](#快速开始)
- [支持的开发环境](#支持的开发环境)
- [文档与资源](#文档与资源)
- [为什么选择 EGE](#为什么选择-ege)
- [构建指南](#构建指南)
- [社区与支持](#社区与支持)
- [历史信息](#历史信息)

## 特性

- **简单易用** — 接口设计直观，与 TC 的 `graphics.h` 高度兼容，初学者也能快速上手
- **高效渲染** — 窗口锁定绘图模式下，640×480 的半透明混合可达 60 FPS
- **功能丰富** — 支持拉伸贴图、图片旋转、透明/半透明贴图、图像滤镜、多种图片格式（BMP/JPG/PNG/GIF 等）
- **灵活绘图** — 绘图可直接针对图像进行，不限于屏幕
- **免费开源** — 仓库采用 LGPL 2.1 许可证；组件原始声明与历史许可说明见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)

## 快速开始

```cpp
#include <graphics.h>

int main()
{
    initgraph(640, 480);       // 初始化窗口
    circle(200, 200, 100);     // 画圆：圆心 (200, 200)，半径 100
    getch();                   // 等待按键
    closegraph();              // 关闭图形窗口
    return 0;
}
```

EGE 模拟了绝大多数 BGI 绘图函数，基本绘图函数的使用方式与 Turbo C / Borland C 基本一致。

> 更多示例请参阅 [官方教程](https://xege.org/beginner-lesson-1.html) 和 [示例程序](https://xege.org/category/demo)。

## 支持的开发环境

以下为 **27.01 候选 SDK** 的工具链范围。IDE 名称本身不能保证 C++ 静态库 ABI 兼容；
源码构建和预编译库的要求不同。

| 开发环境 | 候选预编译库与边界 |
|---|---|
| Visual Studio 2019 / 2022 / 2026 | 最低 MSVC linker **14.29.30133**（VS2019 16.11/v142）；x86/x64、Debug/Release 分离。v143 库需 14.44.35207+；VS2026 可使用兼容的新 linker 与旧库，不提供单独 v145 预编译库。 |
| MSYS2 MinGW-w64 | `lib/mingw64`；实际构建 GCC、CRT、线程模型、异常模型见该目录内工具链记录。 |
| Code::Blocks / CLion / 小熊猫 C++ | 分别提供候选 GCC 14.2.0 / 13.1.0 / 11.4.0-r0 工具链制品；必须与使用者实际编译器 ABI 相符，不能仅凭 IDE 名称选库。 |
| AppleClang / Xcode Command Line Tools | 原生 macOS universal Mach-O 静态库；运行目标 macOS 11.0+，编译需支持 arm64/x86_64 与所需 SDK/framework 的现代 Xcode/CLT。 |
| GCC / Clang（Linux） | 原生 ELF x86_64，Ubuntu 22.04 构建基线；Cairo/X11 开发包，Wayland 会话通过 XWayland。 |
| 旧版 VS / VC6 / Dev-C++ | 旧发布版本与旧工具链脚本仍可参考；不承诺 27.01 预编译兼容，也未验收 27.01 源码在这些旧编译器上构建。 |

源码构建现在至少需要支持 C++11 标准随机引擎的编译器，camera 与完整现代示例需要
C++17。建议现代 MSVC、GCC 或 AppleClang；旧版预编译包请使用其对应旧版本，不要混用
不同版本的头文件和库。详见 [BUILD.md](BUILD.md) 及
[Microsoft 二进制兼容要求](https://learn.microsoft.com/en-us/cpp/porting/binary-compat-2015-2017)。

### 平台状态与差异

| 目标 | 当前状态 | 说明 |
|------|----------|------|
| Windows | 稳定 | GDI/GDI+ 后端，保留 HWND/HDC、资源和 `sys_edit` 等 Win32 能力 |
| macOS 11.0+（部署目标） | 27.01 发布候选 | Core Graphics/AppKit 原生后端，支持 arm64/x86_64；`MUSIC` 使用 AVFAudio |
| Linux 原生 | 27.01 发布候选 | Cairo/Xlib CPU 后端；预编译包仅 x86_64、Ubuntu 22.04 构建基线；依赖系统 Cairo/X11，Wayland 通过 XWayland |

macOS/Linux 上的 Win32 句柄/资源接口（如 `attachHWND`、`seticon(int)`、
`getHDC`）只保留源码兼容签名，不等价于 Windows 资源模型；`sys_edit`
仍仅在 Windows 实现。`graph_star` 是 Win32 屏保 demo，不在 macOS/Linux 构建。
Linux 文本使用 Cairo toy-font API，不承诺复杂文字塑形、字体 fallback 或与 Win32
完全一致的输入法/音频能力；摄像头测试覆盖构建和虚拟设备，不等价于所有真实硬件。
摄像头 demo 首次运行时会请求系统权限。

## 文档与资源

- **新版手册（试用）**　解压 SDK 后打开 `manual/index.htm`，支持离线搜索和代码复制。
- **手册源码**　源码仓库的 `manual/README.md` 介绍 Markdown 编写和构建方式。
- **旧版手册**　[旧版 API 参考](man/api.md) · [原 HTML 入口](man/index.htm)

## IDE 插件

EGE 提供官方 IDE 插件，让项目配置更加简单：

| IDE | 插件 | 安装方式 | 功能 |
|-----|------|---------|------|
| **CLion** | [XEGE Creator](https://plugins.jetbrains.com/plugin/28785-xege-creator) | `Settings → Plugins → Marketplace` 搜索 "XEGE Creator" | 一键创建项目、CMake 自动配置、多平台支持 |
| **VS Code** | [EGE](https://marketplace.visualstudio.com/items?itemName=wysaid.ege) | 扩展面板搜索 "ege" | 一键创建项目、单文件编译运行、跨平台支持 |

### CLion 插件使用

1. 安装插件后，点击 `File → New → Project...`
2. 在左侧项目类型列表中选择 **EGE**
3. 配置项目名称和位置，选择是否使用源码模式
4. 点击 `Create` 即可生成可运行的 EGE 项目

### VS Code 插件使用

1. 安装插件后，打开命令面板（`Ctrl+Shift+P`）
2. 输入 `EGE:` 查看可用命令：
   - `EGE: 在当前工作区设置 ege 项目` - 使用预编译库创建项目
   - `EGE: 在当前工作区设置带有 EGE 源代码的 ege 项目` - 使用源码创建项目
   - `EGE: 构建并运行当前文件` - 快速编译运行单个 cpp 文件
3. 下一个正式 SDK 将提供 `lib/macOS/libgraphics.a`，这是
   AppleClang/Core Graphics 原生 universal 静态库；
   Linux 则提供 `lib/linux/x86_64/libgraphics.a` 的原生 ELF 静态库。
   不再以 MinGW/Wine 作为非 Windows 平台的默认构建和运行方式；
   Linux 主机可显式选择 Windows 交叉编译工具链。旧版插件若仍固定调用 Wine，
   请直接使用新版 SDK 的 CMake 构建，或等待插件更新。详见 [编译指南](BUILD.md)。

> 更多详情请访问插件主页：[CLion 插件](https://github.com/x-ege/ege-clion-plugin) | [VS Code 插件](https://github.com/x-ege/ege-vscode-plugin)

## 为什么选择 EGE

许多学习编程的人从 C 语言开始入门，但现有的教学环境存在一些问题：

1. **Turbo C 环境过时** — DOS 环境与现代操作系统兼容性差，可用颜色有限，编辑功能不便
2. **Windows 图形编程门槛高** — 在 Windows 编程中绘制简单图形需要处理窗口类、消息循环等复杂概念
3. **图形学教学偏离重点** — 计算机图形学课程应聚焦于算法而非平台编程，但 Windows GDI 或 OpenGL 的门槛较高

**EGE 的解决方案**：无论您是 C 语言初学者、编程教师，还是计算机图形学讲师，EGE 都能让您专注于算法和逻辑，而非底层平台细节。

### EGE 的优势

| 特点 | 说明 |
|------|------|
| 轻量依赖 | 图片编解码使用内置 `stb_image` 和 `sdefl/sinfl`；Linux 只链接系统 Cairo/X11，不引入 GUI 框架 |
| 直接像素访问 | `getbuffer` 返回 CPU 权威的顶向下、连续预乘 BGRA 像素；Core Graphics/Cairo 直接复用该 buffer，无 GPU readback |
| 抗锯齿支持 | Windows 使用 GDI+；macOS Core Graphics 与 Linux Cairo 后端共享 `ege_enable_aa` 状态 |
| 预乘 Alpha 优化 | 默认使用 PRGB32；Windows 可调用 `AlphaBlend`，macOS/Linux 在 CPU PixelSurface 上混合后原生呈现 |
| 多图像格式支持 | 支持 PNG, JPEG, BMP, GIF, TGA, PSD, HDR 等常见图像格式 |
| 灵活的图像操作 | 支持图像旋转、缩放、透明贴图、Alpha 滤镜等高级变换 |
| 坐标变换系统 | 提供 `ege_transform_*` 系列函数，支持平移、旋转、缩放等矩阵变换 |
| 完善的输入处理 | 支持键盘、鼠标（含双击、扩展键）、输入法等多种输入方式 |
| 相机捕获支持 | 基于 [ccap](https://github.com/wysaid/CameraCapture) 提供摄像头采集功能 (C++17) |
| 跨编译器兼容 | 源码支持现代原生编译器；发布库必须匹配实际工具链和 ABI，详见上表 |

## 构建指南

EGE 使用 [CMake](https://cmake.org) 作为构建系统。

详细编译步骤请参阅 [编译指南](BUILD.md)。

macOS 原生构建的最小配置为：

```sh
cmake -S . -B build/native \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 \
  -DEGE_DEFAULT_BACKEND=COREGRAPHICS \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF
cmake --build build/native --target xege
```

`11.0` 是原生库的最低部署目标（Mach-O 对象元数据），不是 Xcode/SDK 最低版本。
编译机可以使用更高版本 SDK；构建配置不得把 SDK 版本误当作部署目标。
候选已在较新 Intel/Apple Silicon 系统验证通用库的构建、独立链接、实际窗口和示例，
未在真实 macOS 11 系统全量测试，也未覆盖实体摄像头/音频设备。

Linux 原生最小构建为：

```sh
sudo apt-get install build-essential cmake pkg-config libcairo2-dev libx11-dev
cmake -S . -B build/linux \
  -DEGE_DEFAULT_BACKEND=CAIRO \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF
cmake --build build/linux --target xege
```

实现边界、依赖与测试方法见 [Linux native backend](docs/linux-native-backend.md)。

## 社区与支持

| 渠道 | 链接 |
|------|------|
| 官方网站 | <https://xege.org> |
| 源码仓库 | <https://github.com/x-ege/xege> |
| 社区论坛 | [EGE Club](https://club.xege.org) |
| 百度贴吧 | [ege](http://tieba.baidu.com/f?kw=ege)、[ege娘](http://tieba.baidu.com/f?kw=ege%C4%EF) |
| 教程博客 | [EGE 教程&介绍](https://blog.csdn.net/qq_39151563/article/details/100154767) (作者：[依稀](https://blog.csdn.net/qq_39151563?type=blog)) |
| 邮箱 | <this@xege.org> |
| QQ 群 | 1060223135 |

## 历史信息

<details>
<summary>原作者信息与历史链接（点击展开）</summary>

EGE 图形库最初由 [misakamm](https://github.com/misakamm/xege) 创建。以下为原作者的相关链接（部分已失效）：

| 资源 | 链接 | 状态 |
|------|------|------|
| 原仓库 1 | <http://misakamm.github.com/xege> | 已停止更新 |
| 原仓库 2 | <http://misakamm.bitbucket.org/index.htm> | 已停止更新 |
| Google+ 社区 | <https://plus.google.com/communities/103680008540979677071> | 已关闭 |
| 原作者博客 | <https://misakamm.com> | 无法访问 |
| 原作者邮箱 | <misakamm@gmail.com> | 无法联系 |

目前项目由社区维护，主仓库位于 <https://github.com/x-ege/xege>。

</details>
