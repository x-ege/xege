# 构建与 SDK 兼容性

[对应任务](../CHECKLIST.md#构建与-sdk-兼容性) · [总规划](../PLAN.md)

## 实现方案

先核对[发版计划](../../docs/26.12/26.12%20Release%20Plan.md)和[编译指南](../../BUILD.md)中的支持范围。按平台、架构和编译器记录两项独立结果，并在结果中写明实际生效的语言标准。

| 验证对象 | 做法 | 通过标准 |
| --- | --- | --- |
| 从源码构建库 | 按[顶层选项](../../CMakeLists.txt)开启 C++17，独立构建时关闭摄像头、示例和测试，只构建 `xege` | 约定的编译器与标准能生成静态库，实际编译参数与指定标准一致 |
| 预编译 SDK | 在源码树外解压候选包，使用包内头文件、库及平台系统依赖构建独立程序 | 编译、链接、运行均成功，不引用源码私有头文件、本机其他 XEGE 或测试辅助库 |

复用[英文头文件](../native/public_headers_en.cpp)和[中文头文件](../native/public_headers_zh.cpp)的布局检查，各自单独编译。另用[独立调用源码](sdk/sdk_consumer.cpp)检查 `graphics.h` 的离屏像素与进程状态。macOS 保留 AppKit 两种包含顺序。`HWND` 等类型可声明与资源功能可用分别记录。

## 公开头文件

用 `ctest -C Release -L '^headers$' --output-on-failure` 分别运行 `native.public_headers_en` 和 `native.public_headers_zh`。两者在 GDI、Core Graphics、Cairo 上各自编译类型宽度、布局和句柄指针断言，再链接并调用 `setinitmode`。macOS 还会运行 `native.public_objcxx_headers`。非 Windows 平台的兼容类型只保证这些声明可以使用，原生 HWND、HDC、资源和 `sys_edit` 的操作只在 Windows 验收。

## 独立 SDK 消费

将 [`sdk/`](sdk/) 中的 `CMakeLists.txt` 和 `sdk_consumer.cpp` 一起复制到源码树外。工程只使用显式指定 SDK 的 `include/` 与静态库，不引入 XEGE 源码、私有头文件或测试辅助库。缺少公开头文件、库文件或库路径越出 SDK 时直接配置失败。不会搜索本机其它 XEGE，也不会改为源码构建。平台系统依赖沿用发布包配置。

调用程序使用 C++17 和公开 `graphics.h`，创建 `3×2` 离屏图像、检查尺寸、清除背景并在两角写入已知颜色，再逐点核对 `getpixel` 与 `getbuffer` 的 6 个 ARGB32 值。它不调用 `initgraph`、不访问窗口或设备、不读写文件。失败时报告尺寸或像素坐标和期望/实际值，释放图像后返回 `1`。全部通过返回 `0`。同一源码由仓库的 `api.sdk` 和独立工程的 `sdk.consumer` 使用，前者只证明源码构建的公开调用正常，不能代替候选包验收。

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

候选版改用独立的 `build-26.12` 和对应包路径。若包内目录不同，按实际库文件修改 `EGE_SDK_LIBRARY`。独立工程使用 C++17，禁用语言扩展。保存实际编译命令和程序输出的 `__cplusplus`，MSVC 另记录 `_MSVC_LANG`。保留测试名、退出状态与像素结果。

### 第六批双版本性能链接

默认仍只需上述两个文件。要比较 Windows SDK，在完整仓库内按[双版本链接复核](../../tasks/todo.md#双版本链接复核)分别配置。显式设置 `EGE_BUILD_TEST=ON`、`EGE_ENABLE_PERFORMANCE_TESTS=ON` 后复用同一套[基准源码](../performance/)，窗口再开 `EGE_ENABLE_WINDOW_TESTS`。使用实际包内的 `graphics.h`、`ege.h`、`ege/stdint.h` 和指定库。切换提交或 SDK 后重新配置，保存包来源、编译与链接命令。CSV 分别记录基准提交和 `EGE_VERSION@静态库SHA256`。

2026-12-26，逐字节对照[第四批两个 ZIP](#第四批实包记录)中的三份头和 `lib/mingw64/libgraphics.a`。MinGW-w64 GCC 16.2、C++17 Release 各链接两个 x64 程序，检查命令与二进制中的版本标识。每个工程均保留 `sdk.consumer` 并另注册 6 项。每包的普通路径和包内链接通过，各自 13 个缺件、缺版本、绝对路径或越界反例均在配置时失败。

仅复制双文件时，两版 Windows 交叉构建均只注册 `sdk.consumer`，macOS arm64 的 26.12 包运行通过。这里的 26.12 来自 #403，仅作链接复核。实机验收仍须核对选定候选 SHA 与测量包的对应关系。

## 第四批实包记录

2026-12-26，使用 [#403 候选构建](https://github.com/x-ege/xege/actions/runs/51892136326) 的 `ege-26.12.0.zip`（源码 `3a03bff`）和 [Windows 25.11 发布包](https://github.com/x-ege/xege/releases/tag/v25.11) 的 `ege-25.11.zip`。核对两个压缩包的 SHA-256 后，在仓库外分别解压公开头与目标库，复制相同的两份测试文件。全部使用 Ninja、Release。

| 平台 | 源码库 | 独立 SDK |
| --- | --- | --- |
| macOS 15.7.9，AppleClang 17，arm64 | `api.sdk`、两种公开头和 Objective-C++ 用例均通过 | 候选通用库的 arm64 与 Rosetta x86_64 各运行一次 `sdk.consumer`，均为 `__cplusplus=201103`，6 点通过。Intel 实机待验 |
| Windows x64，MinGW-w64 GCC 16.2.0 交叉构建 | GDI 下中英文头和 `api.sdk` 均链接 | 分别使用两版的 `lib/mingw64/libgraphics.a`，均生成 PE32+ 控制台程序。尚未在 Windows 上比较运行结果 |

另用源码库副本在外部目录反测。缺参数、缺头、缺库、绝对库路径、越界相对路径和越界符号链接均配置失败。在临时副本改错第一个像素期望后，程序返回 1、CTest 返回 8。

Linux x86_64 在无网络的 QEMU 虚拟机中使用 Debian 12 用户空间、内核 6.1、GCC 12.2、CMake 3.25.1、Cairo 1.16 和 X11 1.8.4。候选库 `lib/linux/x86_64/libgraphics.a` 的独立 C++11 Release 调用程序通过。源码库先以 `-O0 -DNDEBUG` 验证，随后按默认 Release 复验。中英文头与 `api.sdk` 均通过。该结果不覆盖 Ubuntu 24.04 的发布作业或真实桌面。

## 第五批 C++17 复核

同一份 [SDK 调用程序](sdk/sdk_consumer.cpp) 在 macOS arm64、Rosetta x86_64 和 Debian 12 x86_64 的源码库与 `3a03bff` 候选 SDK 上均报告 `__cplusplus=201703`，6 个像素全部通过。候选 SDK 使用仓库外的独立工程。Windows x64 交叉编译命令含 `-std=c++17`，源码与候选库均链接成功。

独立库构建 `cmake.source_cxx17` 在 macOS、Debian 和 MinGW-w64 Windows x64 交叉构建中均通过。Ninja Multi-Config 和 Xcode 另在 macOS arm64 Release 复核通过。Windows 的 4 项宿主 CMake 检查均通过，仍需在目标系统运行程序。

## 子项目隔离

在仓库外创建 C++17 宿主工程，先调用 `enable_testing()`，再用 `add_subdirectory` 引入 XEGE。宿主目标只链接 `xege`，用 `static_assert` 检查 `__cplusplus == 201703L`，并创建和释放离屏图像。用两个独立构建目录比较默认设置和 `-DEGE_BUILD_TEST=ON`。

macOS arm64、AppleClang 17、Release 关闭摄像头后，默认只注册宿主一项。第五批显式开启后共 33 项。两次宿主均通过，根项目专有的 `cmake.source_cxx17` 不会在子项目注册。

## Windows x64 交叉构建

2026-12-27 已补充 [Windows 本机运行结果](../WINDOWS.md)，包括 MSVC Win32、x64、MinGW-w64、两版 SDK 和嵌套 CMake 工程的编译器及目标位数检查。下文保留交叉构建时的结果。

使用[仓库工具链](../../cmake/toolchains/mingw-w64.cmake)，在 macOS arm64 上以 MinGW-w64、GCC 16.2.0、Release、关闭摄像头交叉构建 GDI。第三批的 8 个模块程序和 7 个性能程序均已链接。8 个模块程序又单独以 `-std=c++11 -DNDEBUG` 链接默认库，全部生成 x86-64 PE32+ 控制台程序。

第三批宿主机只运行 `ctest -R '^cmake\.'` 的 3 项检查，全部通过。用 `ctest -N -LE performance` 核对公共测试名，在 Windows 上去掉 `-N` 复测。交叉构建结果不计入 Windows 运行通过数。

第四批默认共 23 项，其中 7 项性能测试。启用窗口后新增两条进程退出与一条重开用例，共 26 项。音乐目标在两种配置均编译、链接，不注册运行。4 项 `cmake.*` 中原有 3 项通过，新加的 C++14 编译失败。

## 源码标准回归

根项目用 [`cmake.source_cxx17`](CMakeLists.txt) 单独编译库。在构建目录执行 `ctest -C Release -R '^cmake\.source_cxx17$' -V`，检查 `tests/cmake/source-cxx17/Release` 的缓存和编译命令。沿用外层生成器、编译器、架构和工具链文件，关闭示例、摄像头、临时程序和测试，启用 `EGE_ENABLE_CPP17`。C++ 与 Objective-C++ 均要求标准 17，关闭扩展。配置或编译失败会使该项失败。

第四批曾用旧标准探测源码，结果留在[历史记录](../README.md#第四批验收记录)。当前测试和 CI 统一按 C++17 验收。

## 验收

在启用 `EGE_BUILD_TEST` 的常规构建目录运行 `ctest -C Release -R '^cmake\.' --output-on-failure`，再执行两条独立验证。Windows 以同一份调用源码分别链接 `v25.11` 和候选 SDK，检查公共子集的返回值与绘制结果。Linux 另跑[音乐链接测试](../integration/music/README.md)。缺少工具链时记录未测，不能用配置探测替代目标平台执行。
