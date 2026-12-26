# 构建与 SDK 兼容性

[对应任务](../CHECKLIST.md#构建与-sdk-兼容性) · [总规划](../PLAN.md)

## 实现方案

先核对[发版计划](../../docs/26.12/26.12%20Release%20Plan.md)和[编译指南](../../BUILD.md)中的支持范围。按平台、架构和编译器记录两项独立结果，并在结果中写明实际生效的语言标准。

| 验证对象 | 做法 | 通过标准 |
| --- | --- | --- |
| 从源码构建库 | 按[顶层选项](../../CMakeLists.txt)分别配置默认值和 `EGE_ENABLE_CPP17=OFF`，旧标准验证关闭摄像头、示例和测试，只构建 `xege` | 约定的编译器与标准能生成静态库，实际编译参数与指定标准一致 |
| 预编译 SDK | 在源码树外解压候选包，使用包内头文件、库及平台系统依赖构建独立程序 | 编译、链接、运行均成功，不引用源码私有头文件、本机其他 XEGE 或测试辅助库 |

复用[英文头文件](../native/public_headers_en.cpp)和[中文头文件](../native/public_headers_zh.cpp)的布局检查，各自单独编译。另用[独立调用源码](sdk/sdk_consumer.cpp)检查 `graphics.h` 的离屏像素与进程状态。macOS 保留 AppKit 两种包含顺序。`HWND` 等类型可声明与资源功能可用分别记录。

## 公开头文件

用 `ctest -C Release -L '^headers$' --output-on-failure` 分别运行 `native.public_headers_en` 和 `native.public_headers_zh`。两者在 GDI、Core Graphics、Cairo 上各自编译类型宽度、布局和句柄指针断言，再链接并调用 `setinitmode`。macOS 还会运行 `native.public_objcxx_headers`。非 Windows 平台的兼容类型只保证这些声明可以使用，原生 HWND、HDC、资源和 `sys_edit` 的操作只在 Windows 验收。

## 独立 SDK 消费

将 [`sdk/`](sdk/) 中的 `CMakeLists.txt` 和 `sdk_consumer.cpp` 一起复制到源码树外。工程只使用显式指定 SDK 的 `include/` 与静态库，不引入 XEGE 源码、私有头文件或测试辅助库。缺少公开头文件、库文件或库路径越出 SDK 时直接配置失败。不会搜索本机其它 XEGE，也不会改为源码构建。平台系统依赖沿用发布包配置。

调用程序只使用 C++11 和公开 `graphics.h`，创建 `3×2` 离屏图像、检查尺寸、清除背景并在两角写入已知颜色，再逐点核对 `getpixel` 与 `getbuffer` 的 6 个 ARGB32 值。它不调用 `initgraph`、不访问窗口或设备、不读写文件。失败时报告尺寸或像素坐标和期望/实际值，释放图像后返回 `1`。全部通过返回 `0`。同一源码由仓库的 `api.sdk` 和独立工程的 `sdk.consumer` 使用，前者只证明源码构建的公开调用正常，不能代替候选包验收。

`EGE_SDK_ROOT` 指向完整解压包，`EGE_SDK_LIBRARY` 必须是包内相对路径。按目标平台、架构和工具链选择实际存在的库，不按宿主机推测：

| SDK | `EGE_SDK_LIBRARY` 示例 | 条件 |
| --- | --- | --- |
| macOS 原生 | `lib/macOS/libgraphics.a` | AppleClang/Clang。部署目标默认 `11.0` |
| Linux 原生 | `lib/linux/x86_64/libgraphics.a` | GCC/Clang，系统提供 Cairo、X11、Threads |
| Windows MSVC | `lib/vs2022/x64/graphics.lib` 或 `lib/vs2019/x86/graphics.lib` | 目录、架构与工具链匹配。Debug 改选 `graphicsd.lib` 并构建 Debug |
| Windows MinGW | `lib/mingw64/libgraphics.a`、`lib/codeblocks/libgraphics.a`、`lib/redpanda/libgraphics.a` 或 `lib/mingw-w64-debian/libgraphics.a` | 与该变体的编译器、运行库和 ABI 匹配 |

以下在仓库根目录复制后，于源码树外构建。将包路径及库路径改为待验收对象：

```sh
sdk_check="$(mktemp -d "${TMPDIR:-/tmp}/ege-sdk-consumer.XXXXXX")"
cp tests/cmake/sdk/CMakeLists.txt tests/cmake/sdk/sdk_consumer.cpp "$sdk_check/"
cmake -S "$sdk_check" -B "$sdk_check/build" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
  -DEGE_SDK_ROOT=/absolute/path/ege-26.12.0 \
  -DEGE_SDK_LIBRARY=lib/macOS/libgraphics.a
cmake --build "$sdk_check/build" --config Release
ctest --test-dir "$sdk_check/build" -C Release \
  -R '^sdk\.consumer$' --no-tests=error --output-on-failure
```

Linux 原生只需替换 SDK 与库路径。MinGW 交叉编译须显式提供工具链文件。配置或链接通过不能算目标平台执行通过。MSVC 沿用 CMake 的 `/MD`、`/MDd` 默认运行库并禁用头文件自动链接。MinGW 也禁用自动链接，使用发布包的静态运行库选项，保留控制台输出。

Windows 先将两个文件复制到例如 `C:/sdk-consumer`，然后在相同工具链和机器上分别指定 `v25.11` 与候选版的完整 SDK。两个构建目录必须分开，同一份调用源码与期望保持不变：

```powershell
cmake -S C:/sdk-consumer -B C:/sdk-consumer/build-25.11 `
  -G "Visual Studio 17 2022" -A x64 `
  -DEGE_SDK_ROOT=C:/SDK/ege-25.11 `
  -DEGE_SDK_LIBRARY=lib/vs2022/x64/graphics.lib
cmake --build C:/sdk-consumer/build-25.11 --config Release
ctest --test-dir C:/sdk-consumer/build-25.11 -C Release `
  -R '^sdk\.consumer$' --no-tests=error --output-on-failure
```

候选版改用独立的 `build-26.12` 和对应包路径。若包内目录不同，按实际库文件修改 `EGE_SDK_LIBRARY`。工程对 GCC/Clang 强制 `-std=c++11`。MSVC 没有 C++11 模式，使用工具链的最低可用模式。程序输出 `__cplusplus`，MSVC 另输出 `_MSVC_LANG`，验收时保存编译命令与输出，不把 MSVC 的模式记为严格 C++11。独立包的测试名、退出状态与像素结果均需保留，候选制品核验结果另行记录。

## 第四批实包记录

2026-12-26，使用 [#403 候选构建](https://github.com/x-ege/xege/actions/runs/51892136326) 的 `ege-26.12.0.zip`（源码 `3a03bff`）和 [Windows 25.11 发布包](https://github.com/x-ege/xege/releases/tag/v25.11) 的 `ege-25.11.zip`。核对两个压缩包的 SHA-256 后，在仓库外分别解压公开头与目标库，复制相同的两份测试文件。全部使用 Ninja、Release。

| 平台 | 源码库 | 独立 SDK |
| --- | --- | --- |
| macOS 15.7.9，AppleClang 17，arm64 | `api.sdk`、两种公开头和 Objective-C++ 用例均通过 | 候选通用库的 arm64 与 Rosetta x86_64 各运行一次 `sdk.consumer`，均为 `__cplusplus=201103`，6 点通过。Intel 实机待验 |
| Windows x64，MinGW-w64 GCC 16.2.0 交叉构建 | GDI 下中英文头和 `api.sdk` 均链接 | 分别使用两版的 `lib/mingw64/libgraphics.a`，均生成 PE32+ 控制台程序。尚未在 Windows 上比较运行结果 |

另用源码库副本在外部目录反测。缺参数、缺头、缺库、绝对库路径、越界相对路径和越界符号链接均配置失败。在临时副本改错第一个像素期望后，程序返回 1、CTest 返回 8。

Linux x86_64 在无网络的 QEMU 虚拟机中使用 Debian 12 用户空间、内核 6.1、GCC 12.2、CMake 3.25.1、Cairo 1.16 和 X11 1.8.4。候选库 `lib/linux/x86_64/libgraphics.a` 的独立 C++11 Release 调用程序通过。源码库先以 `-O0 -DNDEBUG` 验证，随后按默认 Release 复验。中英文头与 `api.sdk` 均通过。该结果不覆盖 Ubuntu 24.04 的发布作业或真实桌面。

## 子项目隔离

在仓库外创建 CMake 宿主工程，先调用 `enable_testing()`，再用 `add_subdirectory` 引入 XEGE。宿主程序只链接 `xege`，要求严格 C++11，创建 `2×2` 图像并读回写入的像素。用两个独立构建目录比较默认设置和 `-DEGE_BUILD_TEST=ON`。

macOS arm64、AppleClang 17、Release、关闭摄像头时，默认仅注册宿主的一项测试，未生成编解码样本目录。第三批显式开启后新增 7 项公开接口测试、1 项内部编码测试和 14 项原生测试。两种配置下宿主均通过，`__cplusplus` 保持 `201103L`，未定义 `EGE_TEST_ARTIFACT_DIR`。子项目中的 `api.codec` 通过，`api.putimage` 与[独立构建](../README.md#第三批验收记录)相同，旋转有 19 处断言失败。

第四批复测时，默认仍只有 1 个宿主用例，显式开启后共 26 个。宿主仍以严格 C++11 通过。单独复跑 `api.codec`、`api.sdk`、`integration.music`、控件和两条进程用例均通过，`api.putimage` 保留 19 处失败。未在宿主注册 `cmake.source_cxx14`。

## Windows x64 交叉构建

使用[仓库工具链](../../cmake/toolchains/mingw-w64.cmake)，在 macOS arm64 上以 MinGW-w64、GCC 16.2.0、Release、关闭摄像头交叉构建 GDI。第三批的 8 个模块程序和 7 个性能程序均已链接。8 个模块程序又单独以 `-std=c++11 -DNDEBUG` 链接默认库，全部生成 x86-64 PE32+ 控制台程序。

第三批宿主机只运行 `ctest -R '^cmake\.'` 的 3 项检查，全部通过。用 `ctest -N -LE performance` 核对公共测试名，在 Windows 上去掉 `-N` 复测。交叉构建结果不计入 Windows 运行通过数。

第四批默认共 23 项，其中 7 项性能测试。启用窗口后新增两条进程退出与一条重开用例，共 26 项。音乐目标在两种配置均编译、链接，不注册运行。4 项 `cmake.*` 中原有 3 项通过，新加的 C++14 编译失败。

## 源码标准回归

根项目使用 [`cmake.source_cxx14`](CMakeLists.txt) 单独编译库。执行 `ctest -C Release -R '^cmake\.source_cxx14$' -V`，检查 `tests/cmake/source-cxx14/Release` 下的缓存和编译命令。沿用外层生成器、编译器、架构和工具链文件，关闭示例、相机、临时程序及测试，显式要求 C++14 且不启用语言扩展。只构建 `xege`，配置或编译失败直接使该项失败。作为子项目时不注册这项嵌套构建。

| 环境 | 默认库 | 关闭 `EGE_ENABLE_CPP17` |
| --- | --- | --- |
| AppleClang 17，arm64，Release | 成功 | 强制 C++17 构建成功，强制 C++11 和 C++14 均失败。C++14 编译错误涉及线程队列、信号量、Core Graphics 和音乐 |
| MinGW-w64 GCC 16.2.0，Windows x64 交叉构建，Release | 成功 | `-std=c++14` 的线程队列、信号量编译失败 |
| Debian 12 x86_64，GCC 12.2，Release | 成功 | `-std=c++14` 的线程队列、信号量和 Cairo 编译失败 |

Ninja 在首个任务失败后通常不再启动其他任务。进入主构建目录，运行 `ninja -C tests/cmake/source-cxx14/Release -k0 xege` 继续检查其余源文件。

- 三个平台的 [thread_queue.h](../../src/thread_queue.h#L17) 和 [semaphore.cpp](../../src/sync/semaphore.cpp#L8) 使用 C++17 类模板实参推导。Xcode Release 的首条错误出现在信号量，Ninja 首先报告线程队列。
- [Core Graphics](../../src/backend/macos/CoreGraphicsRenderTarget.cpp#L421)、[macOS 音乐](../../src/music_backend/music_macos.mm#L152) 和 [Cairo](../../src/backend/linux/CairoRenderTarget.cpp#L249) 还使用了 C++14 不提供的 `std::clamp`。

## 复现旧标准问题

在 macOS 仓库根目录使用独立构建目录。C++14 是复现条件，最低支持版本按各工具链分别确认。

```sh
cmake -S . -B build/compat-cxx14 -DCMAKE_BUILD_TYPE=Release \
  -DEGE_BUILD_DEMO=OFF -DEGE_BUILD_TEST=OFF -DEGE_BUILD_TEMP=OFF \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_ENABLE_CPP17=OFF \
  -DCMAKE_CXX_STANDARD=14 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_CXX_EXTENSIONS=OFF \
  -DCMAKE_OBJCXX_STANDARD=14 -DCMAKE_OBJCXX_STANDARD_REQUIRED=ON -DCMAKE_OBJCXX_EXTENSIONS=OFF
cmake --build build/compat-cxx14 --target xege --config Release
```

macOS arm64、AppleClang 17 下，简单的 C++14 调用程序可以链接默认库。上述源码构建在 [thread_queue.h](../../src/thread_queue.h#L17) 的 `std::lock_guard` 模板参数推导处失败。修复后需完整构建，首条报错消失只说明通过了该编译点。

## 验收

在启用 `EGE_BUILD_TEST` 的常规构建目录运行 `ctest -C Release -R '^cmake\.' --output-on-failure`，再执行两条独立验证。Windows 以同一份调用源码分别链接 `v25.11` 和候选 SDK，检查公共子集的返回值与绘制结果。Linux 另跑[音乐链接测试](../integration/music/README.md)。缺少工具链时记录未测，不能用配置探测替代目标平台执行。
