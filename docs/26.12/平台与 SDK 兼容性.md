# 26.12 原生平台与 SDK 兼容性

核对对象是 [#403 的 26.12.0 候选包](https://github.com/x-ege/xege/actions/runs/51892136326)。使用方应先确定目标系统，再选择架构和库目录。下表按公开头文件、各后端实现和候选包中的构建条件整理，实机验证范围见文末。

## 可移植接口与例外

| 接口或用途 | Windows | macOS | Linux |
| --- | --- | --- | --- |
| 窗口、键鼠、绘图、像素和图像文件 | Win32、GDI/GDI+ | AppKit、Core Graphics | Xlib、Cairo。Wayland 桌面需要 XWayland |
| `getHWnd` | 窗口句柄 | 不透明的 NSWindow 标识 | 不透明的 X11 窗口标识 |
| `getHInstance`、`getHDC` | 应用实例、EGE 管理的设备上下文 | 返回空 | 返回空 |
| `attachHWND`、`INIT_CHILD` | 可附着到父窗口 | 附着返回 `grError`，不支持子窗口模式 | 同 macOS |
| `seticon(id)`、`getimage(img, resType, resName)` | 使用 Windows 资源表 | 图标 ID 不生效，资源读取返回 `grParamError` | 同 macOS |
| 文本 | 系统字体，注意输入代码页 | Core Text，需核对字体和显示缩放 | Cairo 简单字体接口，缺字与复杂排版需逐字体检查 |
| `MUSIC` | MCI | 系统音频后端 | 此候选库的工厂符号未解析。合入音乐修复后，无播放后端时打开与播放返回 `MUSIC_ERROR` |
| 摄像头 | Media Foundation | AVFoundation | V4L2 |

非 Windows 的兼容类型只保证声明可用，不赋予 Win32 操作能力。不要释放 `getHWnd` 或 `getHDC` 的返回值。原生无窗口测试用 `EGE_HEADLESS=1`，此时没有窗口句柄。跨平台图片优先从文件或内存读取。相机需要启用 `EGE_ENABLE_CAMERA_CAPTURE`、匹配的 ccap 子模块及设备权限。

依据见[窗口](../../src/window.cpp)、[窗口初始化](../../src/graphics.cpp)、[图像与资源](../../src/image.cpp)、[头文件](../../include/ege.h)、[Linux 后端说明](../linux-native-backend.md)和[音乐修复](https://github.com/x-ege/xege/tree/8bd3b6d/src/music_backend)。

## 区分库源码和调用程序

- **库源码最低标准为 C++17**，关闭相机也一样。线程队列依赖模板实参推导，原生绘图和 macOS 音乐实现使用 `std::clamp`。本分支通过 [`xege` 目标](../../CMakeLists.txt)私有声明该要求。旧参数 `EGE_ENABLE_CPP17=OFF` 会触发警告，可直接删除。
- **作为子项目构建**时，父工程可以保留自己的标准。macOS arm64、AppleClang 17 下，父工程指定 C++14 和 Objective-C++14，库的 `.cpp` 和 `.mm` 均按 C++17 编译，独立调用目标仍按 C++11 编译并通过像素检查。父工程指定 C++20 时，库保留更高标准。可用 [`cmake.source_standard`](../../tests/cmake/source_standard/CMakeLists.txt) 核对目标设置。
- **使用预编译 SDK** 时要分别验证所选接口、编译器和运行库。候选包在 macOS arm64 和 Rosetta x86_64 上通过了独立 C++11 调用程序的编译、链接及 3×2 图像读写。中英文头文件、五角星示例和随机数契约可以按 C++11 编译链接，相机示例使用 C++17。这些样本不能说明每个接口都支持 C++11。
- macOS 用 `lib/macOS/libgraphics.a`，部署目标至少为 11.0。Linux 用 `lib/linux/x86_64/libgraphics.a`，需要 CMake、pkg-config、Cairo、X11 和线程库，其他架构请从源码构建。
- Windows MSVC 预编译库支持 x86、x64。候选包的 [CMake 检查](https://github.com/x-ege/xege/blob/3a03bff/cmake/EgePrebuiltToolchain.cmake)要求链接器至少为 14.29.30133。MinGW 需匹配编译器版本、目标三元组、线程模型、运行库和异常模型。不要把 Linux 交叉编译用的 `mingw-w64-debian` 目录当作 Linux 原生库。

## VS Code 和 CLion

已核对的两个插件版本中，预编译项目模板在 Unix 主机会选择 Windows 交叉编译器。用未安装 MinGW 的 macOS 环境，把模板的 `ege/` 指向候选 SDK，二者均在配置时找不到 `x86_64-w64-mingw32-g++`。安装该编译器也不会让模板自动选择原生 SDK。

- [VS Code EGE 1.0.3 项目模板](https://github.com/x-ege/ege-vscode-plugin/blob/1.0.3/cmake_template/CMakeLists_lib.txt)与[单文件构建器](https://github.com/x-ege/ege-vscode-plugin/blob/1.0.3/src/buildSingleFileUnix.ts)均使用 MinGW，单文件运行还调用 Wine。
- [CLion XEGE Creator 1.1.5 项目模板](https://github.com/x-ege/ege-clion-plugin/blob/1.1.5/assets/cmake_template/CMakeLists_lib.txt)将目标系统设为 Windows。

在 VS Code 终端或 CLion 中直接打开解压后含 `CMakeLists.txt` 的 SDK 根目录，使用本机原生工具链和新的构建目录。以下命令适用于候选 SDK，源码仓库有不同的构建选项。

```sh
cmake -S . -B build/sdk -DCMAKE_BUILD_TYPE=Release -DEGE_BUILD_PACKAGE_TESTS=ON
cmake --build build/sdk --config Release --target graph_5star ege_sdk_random_contract --parallel 4
cmake -E chdir build/sdk ctest -C Release -R '^public\.random_contract$' --output-on-failure
```

应看到 `public.random_contract` 执行并通过。桌面会话中运行 `graph_5star` 应出现旋转五角星。Windows 多配置生成器通常在 `build/sdk/Release/` 下生成 EXE，macOS 和 Linux 单配置生成器在 `build/sdk/` 下生成无扩展名程序。

## 验收边界

本次核对 ZIP 与 7z 的 SHA-256、解压内容、版本号、提交和子模块，并检查库内对象架构。macOS 的 `graph_5star`、`graph_rotateimage`、`camera_base` 双架构链接通过。中英文头文件、离屏画布读写与 PNG 回读、随机数契约在 arm64 原生及 x86_64 Rosetta 下运行通过。模板配置测试未覆盖插件 UI 和自动更新。Intel Mac 实机、Windows 与 Linux 的独立 SDK 运行、设备、安装器及最终包复测仍需分别记录。
