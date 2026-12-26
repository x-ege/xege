# 第六阶段任务与验收步骤

[实施计划](plan.md) · [CI 状态](../tests/CHECKLIST.md#测试基础设施与-ci) · [性能状态](../tests/CHECKLIST.md#性能专项)

任务拆分已批准。只在上述清单按编号勾选。每项都同步对应模块说明，CI 更新 `tests/common/README.md`，性能更新 `tests/tests/README.md`。下列文件列出主要改动，未带目录的文件位于 `tests/performance/`。程序验证与候选版验收分开，反例在隔离目录执行。

## CI 验收

### C1 报告检查

可独立开始。涉及 `tests/native/TEST_MATRIX.md`。

- **验收** 沿用 [check_ctest.py](../tests/common/check_ctest.py) 的平台名单。确认每项恰有一次正常运行，能拒绝缺失、重复、禁用、未运行、跳过、失败、错误及不可读报告。
- **验证** 运行 `python3 -B tests/common/test_check_ctest.py`。在执行平台用 `python3 -B tests/common/check_ctest.py "$REPORT"` 检查该平台的正常、缺项、含失败及破损 XML 样本。仅正常样本返回 0。Windows 使用 `python`。构造的样本只用于验证脚本。

### C2 候选提交矩阵

依赖 C1 和已选定的候选 SHA。涉及 `tests/native/TEST_MATRIX.md`。

- **验收** 按[已批准矩阵](../spec/SPEC-ci-acceptance.md#测试策略与验收标准)逐配置复核。Windows 20 项，macOS 和 Linux 各 23 项。各作业的 CTest、脚本自测、报告检查都须成功。Linux 虚拟 V4L2、Xvfb 与独立 ccap 按原流程核对。
- **验证** 按下方[托管证据](#托管证据)核对每个 checkout SHA、步骤和结论。未探测到的 v145 单列，取消、跳过、仅链接、缺日志或混合 SHA 均不能计通过。

### C3 下载失败产物

依赖 C1。涉及 `tests/native/TEST_MATRIX.md`。

- **验收** 各平台至少一份，核对运行轮次、作业 ID、配置和[上传规则](../.github/actions/ctest-results/action.yml)。使用历史失败时单列 SHA，不能计入 C2。
- **验证** 按[下载命令](#托管证据)解包，交叉核对 `xege-tests.xml`、`Testing/Temporary/Last*.log` 与该配置已生成的文件。指出用例、输入与错误。缺件、过期、没有真实失败样本时保留待验。

## 性能测量

### R1 共用记录

可独立开始。涉及根 `CMakeLists.txt`、`tests/performance/CMakeLists.txt`、`record.h`、`record_test.cpp`。

- **验收** 性能开关默认关闭并参与选项缓存清理。固定列名、单位、运行编号与版本字段。依[记录约定](../tests/tests/README.md#第六阶段记录约定)校验分批输出、转义与峰值内存换算。只提供显式自检目标，不添加第七个测量场景。
- **验证** 按[离屏规格](../spec/SPEC-offscreen-benchmark.md#命令目录与风格)第一条命令配置。运行下方[记录自检](#本机复核)。校验含逗号的字段、缺批、非正耗时、同名冲突、写入失败和未完成文件。重跑不得覆盖旧数据。

### O1 离屏整图复制

依赖 R1。涉及 `CMakeLists.txt`、`offscreen_benchmark.cpp`、`tests/unit/putimage/{copy_sample.h,putimage_test.cpp}`。

- **验收** 复用[贴图测试](../tests/unit/putimage/putimage_test.cpp)的 4×3 样本和 `ege_test::Image`。预分配等大图像，平铺后逐点检查 `SRCCOPY` 和源图。逐次重置目标，计时只含调用。
- **验证** 按[离屏命令](../spec/SPEC-offscreen-benchmark.md#命令目录与风格)构建，将正则中的 `(copy|alpha)` 换为 `copy`。两项均须完成。在独立测试副本中临时改错一个期望像素，须输出坐标、非零退出且无成功记录。重跑 `api.putimage` 对照原失败明细。

### O2 离屏混合

依赖 O1。涉及 `CMakeLists.txt`、`offscreen_benchmark.cpp`。

- **验收** ARGB32 源色 `0x80ff0000`、不透明蓝底、整体因子 128，单次无缩放结果须为 RGB (64, 0, 191)。检查返回值和源图，每次计时前恢复底色。
- **验证** 执行[离屏全部命令](../spec/SPEC-offscreen-benchmark.md#命令目录与风格)，两档各含复制、混合。Linux 另在未设置 `DISPLAY` 与 `WAYLAND_DISPLAY` 的环境运行。反例将实际因子改为 255 并保留原期望，须报告 RGB 差异。既有旋转失败单列。

### W1 窗口与退出

依赖 R1。涉及 `CMakeLists.txt`、`window_benchmark.cpp`、`window_environment_macos.mm`。

- **验收** 使用 `INIT_ANIMATION`，结合平台查询核对真实窗口、客户区、画布、可见范围与缩放。借鉴[已有窗口探针](../tests/native/public_close_callback_appkit.mm)。无桌面或尺寸不满足记未测，运行中关闭须失败。
- **验证** 按[窗口规格](../spec/SPEC-window-benchmark.md#命令目录与风格)配置并构建，按名称单跑 1080p。分别检查无桌面、正常结束、中途关闭。处理窗口事件后再查存活状态，覆盖末帧关闭。正常退出或可控错误须释放图像并关闭窗口，中断不得发布成功文件。

### W2 窗口刷新

依赖 W1。涉及 `window_benchmark.cpp`、`CMakeLists.txt`、`record_test.cpp`。

- **验收** 固定图案并标帧号。每场景预热后留存 140 个逐帧耗时，各批提交速率为 20 帧除以该批实际秒数。标记更新和事件处理排除在调用耗时之外。
- **验证** 执行[窗口全部命令](../spec/SPEC-window-benchmark.md#命令目录与风格)。逐帧之和应等于批调用耗时，且不超过批实际时长。用临时副本模拟超时，确认 CTest 判失败，残留文件不参与汇总。缺少显示证据时只报告提交指标和内存。

### R2 开关与注册

依赖 O2、W2。涉及 `tests/README.md`、根 `CMakeLists.txt`、`tests/performance/CMakeLists.txt`。

- **验收** 按[开关矩阵](#开关矩阵)检查新场景完整名称、标签、串行和 120 秒超时。默认注册与改动前逐名一致，Windows 原七项仍有 `win32;performance` 标签，`-LE performance` 排除全部性能项。
- **验证** 各用独立目录枚举。另在同一目录先启用再关闭性能开关，复查缓存清理、Debug 不生成 Release 成绩、作为子项目时默认不启用。检查实际 C++17 编译命令，选中零项不能代表通过。

## 比较工具

### B1 汇总与反例

依赖 O2、W2。涉及 `summary.py`、`test_summary.py`。

- **验收** Python 3 标准库读取两种记录。逐场景复算均值、中位数、范围与变化率。字段不符、重复批次、非有限值、非正基线、误配被测版本或环境不一致均不得生成有效比较。缺场景或呈现证据时仅报告可用指标及缺口。
- **验证** 执行 `python3 -B tests/performance/test_summary.py`。构造 7 个批均值 10 至 70 ns，步长 10，打乱顺序后中位数应为 40 ns，范围 10 至 70 ns。40 变 50 为 +25%，同值为 0%，帧率下降与耗时上升都要提示复核。

### B2 双版本链接

依赖 O2、W2。涉及 `tests/cmake/sdk/CMakeLists.txt`、`tests/cmake/README.md`、`CMakeLists.txt`。

- **验收** 仅显式开启时让[独立 SDK 工程](../tests/cmake/sdk/CMakeLists.txt)使用相同基准源码，分别链接各自 SDK。保留默认双文件工程和 `sdk.consumer`。不得回退到源码库或其他安装目录。
- **验证** 按[双版本命令](#双版本链接复核)检查两次链接行和头文件搜索路径。缺头、缺库、越界路径必须配置失败。关闭性能开关，按[原说明](../tests/cmake/README.md#独立-sdk-消费)只复制两个文件复测。交叉构建只确认链接。

## 实机验收与归档

### N1 Windows 实机

依赖 R2、B1、B2 和已选定的候选 SHA。将结果索引写入 `tests/tests/README.md`，原始数据单独归档。

- **验收** 同一 Windows 机器、GDI、工具链、运行库、Release、显示环境和输入，候选版与 `v25.11` 各有 6 份完整记录。
- **验证** 在真实桌面执行[双版本命令](#双版本链接复核)与[实机复核](#实机复核)。按场景逐一配对，排除错链、跨机和缺显示证据的结果。

### N2 macOS 实机

依赖 R2、B1 和已选定的候选 SHA。将结果索引写入 `tests/tests/README.md`，原始数据单独归档。

- **验收** Core Graphics 原生架构下完成六项，记录系统、架构、显示缩放及实际像素范围。转译执行结果单列。
- **验证** 按[实机复核](#实机复核)验证每档尺寸与呈现记录。核对 WindowServer 会话及逻辑坐标和实际像素的对应关系，不能只读画布尺寸。

### N3 Linux 实机

依赖 R2、B1 和已选定的候选 SHA。将结果索引写入 `tests/tests/README.md`，原始数据单独归档。

- **验收** Cairo 原生环境完成六项。离屏能脱离显示服务，窗口须在真实桌面运行并记录 X11 或 XWayland 及显示条件。
- **验证** 执行[实机复核](#实机复核)。核对 `ru_maxrss` 从 KiB 到字节的换算。Xvfb 仅验证流程，`XFlush` 返回不能代替显示证据。

### B3 基线与回退复核

依赖 N1、N2、N3。将结果索引写入 `tests/tests/README.md`，原始数据单独归档。

- **验收** 同一候选提交共 18 份，Windows 旧版另有 6 份，按平台、版本、操作和尺寸逐格核对。保留所选编号、原始文件与汇总。macOS、Linux 各建首版基线。
- **验证** 按[汇总命令](../spec/SPEC-performance-baseline.md#命令目录与风格)复算。核对 Windows 六对结果，对区间不重叠或可疑差异同机复测。未定位的差异注明待查，稳定回退记本机缺陷清单，无依据不宣告无回退。

## 验证入口

以下命令从仓库根目录运行。新增目标与脚本只在对应任务实现后执行。不同配置、版本和复测轮次分开保留，命令退出码、注册数和运行数一起核对。

### 托管证据

按目标作业填入仓库、运行 ID、轮次和产物名。C2 只读取前两条，C3 使用失败作业的参数并下载到新目录。产物名使用工作流的作业 ID 与配置。下载命令按运行 ID 选择，若有重跑，还须从作业日志核对具体产物与轮次的对应关系。

```sh
gh run view "$RUN_ID" --repo "$REPO" --attempt "$ATTEMPT" --json url,headSha,attempt,jobs,conclusion
gh run view "$RUN_ID" --repo "$REPO" --attempt "$ATTEMPT" --log
artifact_dir="$(mktemp -d)"
gh run download "$RUN_ID" --repo "$REPO" --name "$ARTIFACT" --dir "$artifact_dir"
find "$artifact_dir" -type f
```

### 本机复核

以下以 macOS 单配置 Release 为例，按任务分别执行。离屏与窗口先按规格配置和构建，再枚举和实跑。对照已知旋转失败时检查具体坐标和错误，不能只看退出码。

```sh
cmake --build build/perf-offscreen --config Release --target ege_performance_record_check
build/perf-offscreen/tests/performance/ege_performance_record_check
cmake --build build/perf-offscreen --config Release --target ege_api_putimage
cmake -E chdir build/perf-offscreen ctest -C Release -R '^api\.putimage$' --output-on-failure
cmake -E chdir build/perf-offscreen ctest -C Release -N -V -R '^performance\.(copy|alpha)\.(1080p|4k)$'
cmake -E chdir build/perf-window ctest -C Release -N -V -R '^performance\.window\.(1080p|4k)$'
```

### 开关矩阵

用[离屏配置](../spec/SPEC-offscreen-benchmark.md#命令目录与风格)替换三个开关和构建目录。以下只计新增六个名称。每组执行两次枚举，分别检查选中和排除列表。另查生成的 CTest 属性确认标签、`RUN_SERIAL` 和 `TIMEOUT`。

| EGE_BUILD_TEST | EGE_ENABLE_PERFORMANCE_TESTS | EGE_ENABLE_WINDOW_TESTS | 离屏 | 窗口 |
| --- | --- | --- | --- | --- |
| OFF | 任意 | 任意 | 0 | 0 |
| ON | OFF 或默认 | 任意 | 0 | 0 |
| ON | ON | OFF | 4 | 0 |
| ON | ON | ON | 4 | 2 |

```sh
cmake -E chdir "$BUILD_DIR" ctest -C Release -N -L '^performance$' -R '^performance\.(copy|alpha|window)\.(1080p|4k)$'
cmake -E chdir "$BUILD_DIR" ctest -C Release -N -LE '^performance$'
```

### 双版本链接复核

以下为 Windows 上拟接入的显式 SDK 模式，在 Git Bash 中对两版各执行一次。`SDK_ROOT` 指向已核对版本的解压目录，`SDK_LIBRARY` 取包内相对路径。`BUILD_DIR` 分别使用 `build/candidate` 和 `build/v25.11`。B2 只核对构建来源，N1 再执行实机复核。

```sh
cmake -S tests/cmake/sdk -B "$BUILD_DIR" -G "Visual Studio 17 2022" -A x64 \
  -DEGE_SDK_ROOT="$SDK_ROOT" -DEGE_SDK_LIBRARY="$SDK_LIBRARY" \
  -DEGE_BUILD_TEST=ON -DEGE_ENABLE_PERFORMANCE_TESTS=ON -DEGE_ENABLE_WINDOW_TESTS=ON \
  -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_CXX_EXTENSIONS=OFF
cmake --build "$BUILD_DIR" --config Release --target ege_offscreen_benchmark -- -verbosity:detailed
cmake --build "$BUILD_DIR" --config Release --target ege_window_benchmark -- -verbosity:detailed
```

### 实机复核

N2 和 N3 按[离屏](../spec/SPEC-offscreen-benchmark.md#命令目录与风格)和[窗口](../spec/SPEC-window-benchmark.md#命令目录与风格)的命令分别构建和运行。N1 在每个已构建的 SDK 目录执行下列命令。

```sh
cmake -E chdir "$BUILD_DIR" ctest -C Release -L '^performance$' \
  -R '^performance\.(copy|alpha|window)\.(1080p|4k)$' -j 1 --timeout 120 --output-on-failure -V
```

每轮按场景核对 7 批、每批 20 次和进程峰值字节数。逐帧记录与观测工具的呈现时间、帧号对应，按观测区间去重。没有呈现证据时保留提交数据并列出缺口。只把选定一轮的文件交给[汇总程序](../spec/SPEC-performance-baseline.md#命令目录与风格)，避免混入旧结果。Windows 的两组测量各在单一 SDK 构建目录内，使用以下命令比较。

```sh
python -B tests/performance/summary.py build/candidate/performance/Release --baseline build/v25.11/performance/Release
```

C2 与 C3 都完成后勾选 CI 总项。候选版三平台六场景全部有证据后勾选测量总项。B3 完成后勾选基线总项。
