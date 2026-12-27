# EGE 测试说明

[任务清单](CHECKLIST.md) · [开发总规划与模块索引](PLAN.md) · [公共与原生测试矩阵](native/TEST_MATRIX.md) · [Windows 原生结果与复测命令](WINDOWS.md) · [Windows 覆盖率](WINDOWS.md#windows-覆盖率)

## 在仓库根目录运行

首次用 `bash tasks.sh --build --test-case api.codec` 配置、构建并运行编解码用例。已有测试构建时可省略 `--build`。默认 Release，Debug 加 `--debug`，自选目录加 `--build-dir build/check`。已有缓存须开启 `EGE_BUILD_TEST`。

**查看结果**　使用 CTest 3.21+ 和 Python 3.8+ 时，脚本在构建目录自动生成 `xege-tests.xml` 和 [`xege-tests.html`](common/README.md#中文离线报告)。成功和失败均可打开终端打印的 HTML 路径。每次实际运行更新同名文件，列表不覆盖它们。

用例表支持按状态、标签和关键词筛选，点击“日志”查看输出。点击“差异像素”列里的数字可跳到下方默认展开的渲染对照区，实际图、参考图和差异图并排显示。一起运行 API 和渲染用例可用 `bash tasks.sh --test-module api --test-module visual`。

```sh
bash tasks.sh --list-tests
bash tasks.sh --test
bash tasks.sh --test-module pixel
bash tasks.sh --test-case api.codec
bash tasks.sh --list-tests --test-module api --test-module unit
bash tasks.sh --test-module visual --test-case visual.text
```

`--list-tests` 只列匹配的名称与标签。`--test` 跑当前配置下所有已注册用例，包括显式启用的窗口或性能测试。模块按 CTest 标签完整匹配，`pixel` 也可能选中原生用例。用例按完整名称匹配，点号按字面处理。同一选项重复取并集，模块和用例同时指定取交集。`--target` 只选择构建目标。未选中用例、全部跳过或禁用都会返回非零。详见[入口检查](common/README.md#本地测试入口)。

在 Windows 上，`bash tasks.sh --test-module drawing` 选择全部离屏绘图专项。按 `--test-module putimage` 可同时运行公共贴图用例和同目录的 Windows 绘图用例。按 `--test-case api.composite_edges` 仍只选择该项。各模块的用例设计见[总规划](PLAN.md)，当前实测见[绘图目标与分支复测](WINDOWS.md#绘图目标与分支复测)。

## 平台与工具链

[项目说明](../README.md#平台状态与差异)将 Windows 列为稳定后端，macOS 和 Linux 原生后端为预览。26.12 以三平台 SDK 为发布目标。公共测试只调用三者共有的接口，Win32 句柄、资源和 `sys_edit` 另行验收。

| 26.12 目标 | 系统版本与架构 | 构建及测试环境 |
| --- | --- | --- |
| Windows · GDI/GDI+ | [25.11](../doc/Release-25.11.md#环境要求) 声明 Windows 7 及以上，26.12 的最低系统版本待复核。[发布配置](../.github/workflows/release.yml)覆盖 MSVC x86、x64 和 MinGW-w64 x64 | [MSVC](../.github/workflows/msvc-build.yml) v142、v143 和可用时的 v145，[MSYS2 MinGW-w64](../.github/workflows/mingw-windows-build.yml)，运行器 `windows-latest` |
| macOS · Core Graphics/AppKit | [macOS 11.0 及以上](../BUILD.md#macos-原生-core-graphics-构建)，arm64、x86_64 | AppleClang 与 Xcode 命令行工具，[CI](../.github/workflows/macos-native-coregraphics-build.yml) 使用 `macos-latest`，通用库的两种架构需分别验收 |
| Linux · Cairo/Xlib | 原生 SDK 目标 x86_64，[CI](../.github/workflows/linux-native-cairo-build.yml) 使用 Ubuntu 24.04，其他发行版和最低 glibc 版本待验证 | GCC 或 Clang、pkg-config、Cairo 和 X11 开发包。桌面使用 X11 或 XWayland，窗口测试可用 Xvfb |

运行器版本只说明 CI 在哪里执行。Windows 旧系统需验证运行库依赖，Linux 还需核对预编译库所需的 glibc 和 libstdc++ 符号版本。Linux 上的 MinGW 交叉构建只验证 Windows 目标的编译与链接。

[开发环境说明](../README.md#支持的开发环境)推荐 Visual Studio 2017 至 2026，并列出 2010 至 2015 的旧版支持。旧版工具链未纳入当前测试作业，26.12 的源码构建和预编译 SDK 兼容结果分别记录在[构建与 SDK 兼容性](cmake/README.md)。

### CMake 与 C++ 标准

- [顶层配置](../CMakeLists.txt)声明 CMake 3.13 起。使用同版本 CTest，旧版本用 `cmake -E chdir <构建目录> ctest`。根项目默认启用 `EGE_BUILD_TEST`，作为子项目时默认关闭。
- [必测用例检查](common/README.md#必测用例检查)使用 CTest 3.21 起提供的 `--output-junit` 和 Python 3 标准库。常规编译和本地运行测试无需 Python。
- 库源码、测试程序及 SDK 验收调用方统一使用 **C++17**。构建时保留 `EGE_ENABLE_CPP17=ON`，根项目的 [`cmake.source_cxx17`](cmake/README.md#源码标准回归) 另行编译不含测试和摄像头依赖的库。
- [模块用例](unit/CMakeLists.txt)、[渲染场景](visual/CMakeLists.txt)、[音乐程序](integration/music/CMakeLists.txt)和[独立 SDK 工程](cmake/sdk/CMakeLists.txt)在各自目标指定 C++17。测试设置不写入宿主或 SDK 的编译选项。
- `native.*` 原生测试的文件产物使用 `std::filesystem`。实际摄像头采集还需要 `3rdparty/ccap`。基础测试可关闭采集。

## 运行公共测试

需要 CTest 正则或并行选项时，在对应构建目录执行。以下执行命令要求 CTest 支持 `--no-tests=error`，旧版请使用上面的脚本。多配置生成器的 `-C` 须与构建配置一致。第一条命令同时运行纯计算和公开接口用例。

```sh
ctest -C Release -L '^(unit|api)$' --no-tests=error --output-on-failure
ctest -C Release -N -L '^headless$'
ctest -C Release -L '^unit$' --no-tests=error --output-on-failure
ctest -C Release -L '^pixel$' --no-tests=error --output-on-failure
ctest -C Release -R '^api\.pixel$' --no-tests=error --output-on-failure
ctest -C Release -j 4 -L '^(unit|api|internal)$' --no-tests=error --output-on-failure
```

| 名称 | 范围 |
| --- | --- |
| [`unit.color`](unit/color/README.md) | 通道、灰度、HSL/HSV、预乘和混合 |
| [`api.pixel`](unit/pixel/README.md) | 离屏像素读写和视口 |
| [`api.image`](unit/image/README.md) | 创建、调整尺寸、子图复制与释放 |
| [`api.primitives`](unit/primitives/README.md) | 线段、矩形、圆、椭圆、多边形、画笔、填充、裁剪与异或 |
| [`api.putimage`](unit/putimage/README.md) | 整图和局部复制、交集裁剪、缩放与旋转、透明色及 Alpha 混合 |
| [`api.codec`](unit/codec/README.md) | 四种格式独立解码、指定尺寸加载、透明 PNG 和奇数宽 BMP 保存回读、加载失败后复用原图像 |
| [`api.path`](unit/path/README.md) | 变换拼接与重置、图像隔离、路径副本与包围盒、非零视口命中及物理填充 |
| [`api.text`](unit/text/README.md) | 中英文和混排度量、空串、可见范围、同一锚点的横纵对齐与半幅裁剪 |
| [`visual.alpha`、`visual.clip`、`visual.rotate`、`visual.path`、`visual.text`](visual/README.md) | 分场景核对特征点和 PNG 回读。用 `ctest -C Release -L '^visual$' --output-on-failure` 生成候选图 |
| [`api.sdk`](cmake/README.md) | 与独立 SDK 共用源码，检查源码库的公开离屏调用和缓冲区 |
| [`native.public_headers_en`、`native.public_headers_zh`](cmake/README.md) | 英文与中文头文件的独立编译、链接和运行，使用 `-L '^headers$'` |
| [`unit.utility`](unit/utility/README.md) | 随机数、向量、压缩与代码页 |
| [`internal.utility`](unit/utility/README.md) | 内部编码转换，单独使用 `-L '^internal$'` 运行 |

CI 在 [MSVC、MinGW、Core Graphics 和 Cairo 工作流](native/TEST_MATRIX.md#required-public-tests)中检查表中所有用例。从运行页面下载 `xege-report-<作业名>-<配置>`，解压后直接打开 `xege-tests.html`。测试失败仍会生成报告。需要原始诊断时另下载 `xege-tests-<作业名>-<配置>`，在 `xege-tests.xml` 或 `Testing/Temporary/LastTest.log` 中按测试名定位。缺少有效 XML 时只保留已有的诊断文件，详见[基础设施说明](common/README.md#持续集成)。

### 失败处理

已知问题的样本随模块正常运行。断言不符合契约时测试返回非零，CI 也应失败。在构建目录运行 `ctest -C Release -j 4 --output-on-failure` 可继续执行其他独立用例，用 `ctest -C Release --rerun-failed --output-on-failure` 重跑上次失败项。开发完成和验收通过分别记录在[清单](CHECKLIST.md)中。

### 第五批验收记录

2026-12-26，`chore_unittest`。场景程序见 `1e7d25e`，本批按 `c4ea684` 的 C++17 配置复测。关闭示例、窗口和摄像头，未执行性能测试。按名称运行 `ctest -C Release -R '^(api\.(path|text)|visual\..*)$' -j 4 --output-on-failure` 可复现新增 7 项。

| 源码库与运行方式 | 结果 |
| --- | --- |
| macOS 15.7.9、AppleClang 17、Ninja，arm64 Debug、Release 与 Rosetta x86_64 Release | 每轮 30/37 通过。原有 `unit.color`、`api.pixel`、`api.image`、`api.putimage`、`unit.utility` 失败。新增 `visual.clip`、`visual.rotate` 分别复现越界写入和漏绘 |
| Debian 12 x86_64 虚拟机、GCC 12.2、Cairo 1.16、Ninja Release | 24/33 通过。除上述 7 项失败外，`api.primitives` 有 22 处圆与椭圆偏差，`integration.music` 仍缺少后端符号 |
| Windows x64、MinGW-w64 GCC 16.2、Release 交叉构建 | 全部链接，注册 30 项，含 7 个性能程序。宿主 4 项 CMake 检查通过。未在 Windows 运行 |

macOS、Linux 均无跳过。两平台的源码库和 [#403 候选 SDK](cmake/README.md#第五批-c17-复核) 在新增用例中均为 5/7 通过。`api.path`、`api.text` 和混合、路径、排版三幅图通过。另两幅图见[各后端参考图与差异记录](visual/reference/README.md)。单独构建库的 `cmake.source_cxx17` 均通过。报告脚本仍因真实失败返回 1。

### 第四批验收记录

2026-12-26，`chore_unittest`，第四批代码截至 `6631909`。关闭摄像头采集和示例，未执行性能测试。各轮未跳过用例。CI 检查 [13 项跨平台必测和 3 项平台必测](common/README.md#必测用例检查)。离屏用例可用 `ctest -C Release -L '^(headers|sdk|music|lifecycle)$' -L '^headless$' --output-on-failure` 复测。旧标准编译结果仅为第四批历史记录，当前按[源码标准回归](cmake/README.md#源码标准回归)验收。

| 源码库与运行方式 | 结果 |
| --- | --- |
| macOS 15.7.9，AppleClang 17，arm64 Debug、Release 与 Rosetta x86_64 Release，不开窗口 | 每轮 24/30 通过。保留第三批的 `unit.color`、`api.pixel`、`api.image`、`api.putimage`、`unit.utility` 五项失败。当时的 C++14 源码检查也失败 |
| 同机 arm64 Release，显式开启窗口，随机顺序 | 26/34 通过。原有两个窗口用例通过，另有[重开时未换样式](integration/lifecycle/README.md#窗口重开和候选版对照)和[系统调整尺寸丢失内容](integration/lifecycle/README.md#系统调整尺寸与主动调整尺寸)两项失败 |
| Debian 12 x86_64 虚拟机，GCC 12.2，Cairo 1.16，Release，开启 Xvfb 窗口 | 19/29 通过。除上面 8 项外，`api.primitives` 有 22 处圆与椭圆偏差，[独立音乐程序](integration/music/README.md)缺少后端符号 |
| Windows x64，MinGW-w64 GCC 16.2，交叉构建 | 默认构建与窗口目标均链接成功。宿主仅运行 4 项 CMake 检查，3 项通过，C++14 构建失败。Windows 运行未验收 |

[独立 SDK](cmake/README.md#第四批实包记录)使用 #403 的 `3a03bff`，与上表源码版本分开计数。候选版像素调用、两条进程退出及两类窗口用例在 macOS 与 Linux 的本机验证环境通过。Linux 音乐链接仍然失败。Windows 两版 SDK 只比较了编译和链接。

### 第三批验收记录

2026-12-26，`chore_unittest` 的 `7b1be8d`，macOS 15.7.9、AppleClang 17、CMake 3.31.8。关闭示例、窗口和摄像头。按名称复验两个新增程序可运行 `ctest -C Release -R '^api\.(putimage|codec)$' --output-on-failure`。

| 环境 | 结果 |
| --- | --- |
| Core Graphics，Ninja，arm64 Debug 和 Release、Rosetta x86_64 Release | 每轮 26 项中 21 项通过，无跳过。[第二批](#第二批验收记录)的 4 项失败仍在。新增失败为 [`api.putimage`](unit/putimage/README.md#旋转本地验证)，放大漏绘 15 点、非方形旋转漏绘 4 点。[`api.codec`](unit/codec/README.md) 及原生光栅、保存回读用例均通过 |
| macOS arm64，Cairo 1.18.4 离屏探针 | 8 个模块中 `api.codec`、`internal.utility` 通过。除上述 5 项失败外，`api.primitives` 仍有圆和椭圆偏差。两项新增程序的输出与 Core Graphics 一致 |
| Windows x64，MinGW-w64 GCC 16.2.0 | [交叉链接](cmake/README.md#windows-x64-交叉构建)通过，Windows 和 Linux 系统运行待验收 |

8 项必测程序在 arm64 Release 随机排序后串行、四路并行的结果及日志一致。编解码样本和产物按配置隔离。两项新增程序单独启用 ASan 时未收到额外诊断。UBSan 在[指定尺寸加载](unit/codec/README.md#缩放动态检查)中报告两类问题。

### 第二批验收记录

2026-12-26 在 `chore_unittest` 分支验证，关闭示例、窗口、摄像头和采集。具体输入和断言见上表中的模块文档。

| 环境 | 结果 |
| --- | --- |
| macOS 15.7.9，AppleClang 17，Core Graphics，arm64 Debug 和 Release，Rosetta x86_64 Release | 每轮 24 项中 20 项通过，4 项失败。`unit.color` 报灰 128 的 HSL 偏差，`api.pixel` 报裁剪范围差异，`api.image` 报调整后视口未重置，`unit.utility` 报有界随机数恒为零 |
| macOS arm64，Cairo 1.18.4 离屏探针 | 直接运行 6 个模块程序，除上述 4 项外，`api.primitives` 在圆和椭圆上失败。`internal.utility` 通过。Linux 系统实跑待验收 |
| Windows x64，MinGW-w64 GCC 16.2.0 交叉构建 | [6 个模块测试程序链接成功](cmake/README.md#windows-x64-交叉构建)。Windows 系统实跑待验收 |

arm64 上 6 项模块测试的串行、四路并行和随机顺序结果一致。Debug 加入 AddressSanitizer、UBSan 后仍有相同的 4 项失败，未收到这两种检查器的额外诊断。以上结果未覆盖真实 Intel 设备、窗口或摄像头。

## macOS 原生契约测试

`tests/native/` 覆盖 Core Graphics/AppKit 后端，完整分类见
[TEST_MATRIX.md](native/TEST_MATRIX.md)。默认套件为 headless，不创建窗口、
不请求摄像头权限，也不播放声音。

```sh
cmake -S . -B build/mac-tests \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 \
  -DEGE_DEFAULT_BACKEND=COREGRAPHICS \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF \
  -DEGE_BUILD_TEST=ON \
  -DEGE_BUILD_DEMO=ON \
  -DEGE_BUILD_TEMP=OFF \
  -DEGE_ENABLE_WINDOW_TESTS=OFF
cmake --build build/mac-tests --parallel
cmake -E chdir build/mac-tests ctest --output-on-failure
```

其中包括公开中/英文头文件、EGE/AppKit 在 Objective-C++ 中的两种 include
顺序、像素/基本图元、图像编解码、文本、增强
API、控件焦点、`MUSIC` 文件生命周期、进程退出码和 CMake/发布契约。
生成的 PNG、BMP 和音频样本按配置和测试名放在 `build/mac-tests/test-artifacts/Release/<测试名>/`。例如全局画布的截图为 `native.ege_api_smoke/ege-api-headless.png`。

### 可见窗口测试（显式 opt-in）

```sh
cmake -S . -B build/mac-window-tests \
  -DCMAKE_BUILD_TYPE=Release \
  -DEGE_BUILD_TEST=ON \
  -DEGE_BUILD_DEMO=ON \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF \
  -DEGE_ENABLE_WINDOW_TESTS=ON
cmake --build build/mac-window-tests --parallel
cmake -E chdir build/mac-window-tests ctest --output-on-failure \
  -R 'native\.(mac_window_smoke|public_close_callback_contract|ege_window_(reopen|resize)_contract)|demo\..*\.launch'
```

这组测试会短暂显示 AppKit 窗口，需要登录的 WindowServer 会话。无 GUI
会话时返回 77 并标记为 `Skipped`；`Skipped` 不是运行通过。camera demo
仅做 build/link，不注册到该套件。

## Linux 原生契约测试

安装 [Cairo 和 X11 开发包](../BUILD.md#linux-原生-cairoxlib-构建)后，在仓库根目录执行无窗口测试。复核中文排版时，在 Debian 或 Ubuntu 安装 `fontconfig` 和 `fonts-noto-cjk`，按[文字样本说明](unit/text/README.md#公开用例)核对字体。

```sh
cmake -S . -B build/linux-tests -DCMAKE_BUILD_TYPE=Release \
  -DEGE_DEFAULT_BACKEND=CAIRO -DEGE_BUILD_TEST=ON \
  -DEGE_BUILD_DEMO=OFF -DEGE_BUILD_TEMP=OFF \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_ENABLE_CAMERA_TESTS=OFF \
  -DEGE_ENABLE_WINDOW_TESTS=OFF
cmake --build build/linux-tests --parallel
cmake -E chdir build/linux-tests ctest --output-on-failure
```

[Linux CI](../.github/workflows/linux-native-cairo-build.yml) 还显式开启 Xvfb 窗口测试和虚拟 V4L2 摄像头测试。

## 跨平台性能测量

默认关闭 `EGE_ENABLE_PERFORMANCE_TESTS`。使用 C++17，按[离屏命令](../spec/SPEC-offscreen-benchmark.md#命令目录与风格)配置 Release 并构建，可跑 4 项。按[窗口命令](../spec/SPEC-window-benchmark.md#命令目录与风格)另启 `EGE_ENABLE_WINDOW_TESTS` 并构建，增加 2 项。先按名称核对数量，再执行各规格的串行命令。

```sh
cmake -E chdir build/perf-offscreen ctest -C Release -N -L '^offscreen$' -R '^performance\.(copy|alpha)\.(1080p|4k)$'
cmake -E chdir build/perf-window ctest -C Release -N -L '^window$' -R '^performance\.window\.(1080p|4k)$'
```

零项或跳过均不能计为完成。`-LE performance` 一并排除新增测量及 Windows 历史套件。[记录约定](tests/README.md#第六阶段记录约定)说明运行编号、环境、校验和汇总方法。

## Windows putimage/性能套件

`tests/tests/` 是历史 Win32 GDI 性能/运行烟雾套件，直接链接 Windows 系统
库，因此只在 Windows 目标上加入构建。它覆盖 `putimage*`、Alpha/透明色和
旋转等场景，但主要输出计时结果，没有稳定的像素正确性断言，不作为 CI
正确性门禁。

开启 `EGE_ENABLE_WINDOW_TESTS` 后，`win32.benchmark_inputs` 单独核对重复显隐、调整尺寸和七种图案。它不计时，使用 `win32;window` 标签。七项历史性能程序建议串行执行，见 [Windows 复测记录](WINDOWS.md#性能测量)。

```powershell
cmake -S . -B build/windows-tests -DEGE_BUILD_TEST=ON -DEGE_BUILD_DEMO=OFF
cmake --build build/windows-tests --config Release --parallel
cmake -E chdir build/windows-tests ctest -C Release --output-on-failure -LE performance
cmake -E chdir build/windows-tests ctest -C Release -j 1 --output-on-failure -L performance
```

可执行文件通常位于 `build/windows-tests/bin/Release/`（具体取决于生成器）。
性能结果会受机器负载、调试/发布配置和窗口会话影响，不应作为跨机器
稳定性结论。Windows CI 使用 `-LE performance` 运行公共用例和 CMake
契约。最后一条 `-L performance` 命令仅供人工运行。

## 覆盖边界

- macOS 和 Linux 默认检查摄像头帧的内存复制。真实设备、系统授权和长时间运行需要单独验收。
- macOS 的 `MUSIC` 测试使用生成的静音 WAV 和无效输入，不验证扬声器输出。
- macOS 发布 CI 会编译并链接 x86_64 架构的库，Intel Mac 实机运行结果另行记录。
