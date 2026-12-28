# 测试基础设施与 CI

[对应任务](../CHECKLIST.md#测试基础设施与-ci) · [总规划](../PLAN.md)

支持范围见[平台与工具链](../README.md#平台与工具链)。修改测试依赖时，在该表中区分测试目标、库源码和 SDK 调用方的要求。

## 格式检查

测试源码直接使用[仓库根配置](../../.clang-format)。C++17，四空格缩进，函数定义的左花括号换行。修改后从仓库根目录检查，本轮使用 clang-format 21.1.4。

```sh
git ls-files -z -- 'tests/*.cpp' 'tests/*.mm' 'tests/*.h' | xargs -0 clang-format --dry-run --Werror
```

## 本地测试入口

[tasks.sh](../../tasks.sh) 直接查询 CTest，选项和组合示例见[运行说明](../README.md#在仓库根目录运行)。历史 [run_tests.sh](../run_tests.sh) 仅服务七个 Windows 性能程序。新增测试沿用 CTest 注册和标签，无需维护第二份名单。

脚本拒绝已关闭测试的缓存，避免重新配置后运行残留用例。支持时使用 `--no-tests=error`，旧版先用相同条件执行 `-N`。CTest 退出非零时保留原值，退出零时还需至少一项实际通过。列表不覆盖报告，实际运行前清除旧 XML 和 HTML。支持 JUnit 的 CTest 将本轮结果写到构建目录的 `xege-tests.xml`。单项和模块结果不送入全套必测检查。

从仓库根目录运行 `python3 -B tests/common/test_tasks.py`。使用独立的临时 CMake 工程，覆盖带空格的目录、字面匹配、交集和并集、空选择、关闭测试、未构建、禁用、跳过与真实失败。macOS 上已验证 CTest 3.13.2、3.31.8 和 4.1.2。

## 中文离线报告

本地通过 `tasks.sh` 运行，自动用 [Python 脚本](ctest_report.py) 和[页面模板](ctest_report.html)生成同目录的 `xege-tests.html`。只需 Python 3.8+ 标准库。CTest 低于 3.21 时保留终端和日志，无合适的 Python 时保留已有 XML。两种情况都提示缺少的条件。转换出错会让原本通过的命令返回非零。测试已经失败时保留 CTest 退出码。

用例表列出状态、名称、标签、耗时、差异像素和日志。有未通过项时先显示这些用例，切回“全部状态”可查看所有结果。支持标签筛选、搜索名称或日志，以及展开可见行的日志。禁用 JavaScript 时直接展开全部日志，筛选和差异图需要启用脚本。较早的 CTest 不写标签，自动流程通过 `--read-labels` 从当前构建目录读取注册信息。日志以 JUnit 保存的文本为限，截断时回查 `Testing/Temporary/LastTest.log`。只统计 XML 中实际列出的用例，成功转换不代表通过全套验收。

**渲染对照**默认展开，显示本轮全部图片，表格筛选不影响这里的内容。点击表中差异像素数定位图片，点击图旁“查看日志”返回对应行。浏览器离线逐像素比较同尺寸图片的 RGB，粉色突出差异，白圈辅助定位零星差异。页面列出差异点数、首个坐标（从左上角零起算）和最大通道差。每个用例展示一个样本，整图统计不改变用例的断言和容差。

- 五个[渲染场景](../visual/README.md)按构建缓存中的后端选择[已审核的参考图](../visual/reference/README.md)，覆盖 GDI、Core Graphics 和 Cairo。
- 八个离屏 API 用例用 `saveComparison` 保存实际图，并按样本期望生成参考图。样本分别为单点裁剪、调整尺寸后的视口、实心圆、旋转放大、BMP 解码、路径填充、文字半幅裁剪和教程顺序的四点渐变三角带。独立诊断 `api.gradient_square` 也显示边界顺序四点方形的实际图与期望图，保留真实失败结果。实心圆按理想半径与线宽计算，后端边缘取整可能产生少量差异。文字以同轮未裁剪的字形为基础，验证裁剪范围。
- 保存后检查 PNG 结束块，写入不完整时用例失败，不为该文件输出 `artifact=` 记录。报告只嵌入匹配配置、用例日志及运行时间的图片，忽略 JUnit 生成后改写的文件。无有效实际图时表中提示“无本轮图”。缺少参考图或尺寸不同时保留可用图片并说明原因。

新程序从当前目录的 `.keep` 读取 CMake 生成的相对标记，验证后输出 `artifact_directory=test-artifacts/<配置>/<测试名>`。标记缺失或不匹配时输出 `unmatched`，报告拒绝配对已有图像。这项检查不能证明复制的同名目录或其它构建中的图像来源。声明只用于校验，不作为读取路径，也不包含机器绝对路径。旧 XML 没有目录声明时仍可离线转换，沿用文件名、配置和时间校验，不能补证旧程序实际使用的工作目录。

从仓库根目录手工转换独立 XML 和执行脚本自测可用下列命令。独立转换不会自动查询本机 CTest，已知原退出码时可另加 `--ctest-exit-code`。

```sh
python3 -B tests/common/ctest_report.py build/check/xege-tests.xml --config Release
python3 -B tests/common/test_ctest_report.py
```

## 注册与复用

[顶层构建](../../CMakeLists.txt) 在 `EGE_BUILD_TEST` 下统一注册[公共用例](../unit/CMakeLists.txt)。[Windows 性能程序](../CMakeLists.txt)和[原生后端测试](../native/CMakeLists.txt)仍按平台加入。

1. 在 `tests/unit/<模块>/` 下创建测试源文件并包含 `"test_support.h"`。用 `ege_add_module_test(unit color color/color_test.cpp)` 注册纯计算，用 `ege_add_module_test(api pixel pixel/pixel_test.cpp)` 注册离屏调用。内部接口单独使用 `internal` 类型，私有头文件路径仅加到对应目标。测试名为 `<类型>.<模块>`，标签为类型、模块和 `headless`，超时 15 秒。
2. [公共辅助代码](test_support.h)提供 `Image`、`EGE_CHECK`、`EGE_CHECK_EQ(实际值, 期望值)`、`checkViewport`、`writePixels`、`checkedBuffer` 和 `checkPixels`。用 `writePixels` 核对尺寸并写入已知像素。用 `checkedBuffer` 读取指定尺寸的图像，句柄无效、尺寸不符或缓冲区为空时报告样本名并返回空指针。用 `return ege_test::finish("测试名")` 返回结果。Release 下断言仍生效。
3. 公共用例只链接 `xege`，Windows 显式定义 `EGE_GRAPH_NO_LIB`。直接创建 `PIMAGE` 并传给绘图接口，避免 GDI 的 `initgraph` 创建窗口。`EGE_HEADLESS=1` 只用于支持它的原生全局画布测试。
4. `std::filesystem` 产物处理留在[原生辅助代码](../native/test_support.h)，公共测试和候选 SDK 调用统一使用 C++17。

## 隔离和诊断

已知缺陷按[失败处理规则](../README.md#失败处理)正常执行并返回非零。保留正确期望与原有容差，继续运行其余独立用例。

每个 CTest 用例在独立进程运行，进程内的多个场景各自创建图像、还原改动的绘图状态。`checkViewport` 逐项核对视口边界和裁剪开关，失败时打印完整期望和实际值。`checkPixels` 按行比较整图，报告场景、视口、裁剪标志、首个差异的逻辑与物理坐标、期望值、实际值和差异点数。默认精确比较 ARGB32。GDI 复制只保证可见颜色时显式传入 `0x00ffffffU` 掩码。

文件按 `<构建目录>/test-artifacts/<配置>/<测试名>/` 隔离。原生用例通过 `ege_test::artifacts()` 创建目录。CMake 将四个编解码样本原样复制到各配置独立的 [`api.codec/fixtures/`](../unit/codec/README.md)。CTest 在 `api.<模块>/` 下生成 `<模块>.actual.png` 和 `<模块>.reference.png`，在 `visual.<场景>/` 下生成 `<场景>.actual.png`。直接运行程序也需先切换到对应目录，同名输出会被替换。要保留同一配置的两轮输出时使用不同构建目录。

`native` 标签标识原生套件。`headless` 包含公共用例和无需窗口、设备的原生用例。窗口用例标记 `window`，Linux 虚拟摄像头标记 `virtual`，均须单独启用。按模块筛选时可加第二个 `-L '^headless$'` 限定运行条件。

## 持续集成

按 [CI 验收规格](../../spec/SPEC-ci-acceptance.md)分别复核[候选提交与失败产物](../../tasks/plan.md#ci-的两类证据)。按实际检出的完整 SHA 归组，通过记录与失败样本分别注明作业链接和运行轮次。详见 [C1 至 C3 验收步骤](../../tasks/todo.md#ci-验收)和[托管证据核对命令](../../tasks/todo.md#托管证据)。性能测量单独归档。

| 平台 | 工作流 | 执行范围 |
| --- | --- | --- |
| Windows | [MSVC](../../.github/workflows/msvc-build.yml)、[MinGW](../../.github/workflows/mingw-windows-build.yml) | v142、v143、可用时的 v145 和 MSYS2 运行 Debug、Release，保留 `-LE performance` |
| macOS | [Core Graphics](../../.github/workflows/macos-native-coregraphics-build.yml) | Debug、Release 运行公共用例和原生契约，默认不出现窗口或权限提示 |
| Linux | [Cairo](../../.github/workflows/linux-native-cairo-build.yml) | Release 保留 Xvfb 和虚拟 V4L2 验收，ccap 与 XEGE 分开运行和记录 |

六个 CTest 作业复用[报告检查与上传步骤](../../.github/actions/ctest-results/action.yml)。CTest 和必测名单检查各自保留失败状态。即使其中一项失败，后续步骤仍尝试生成[中文报告](#中文离线报告)。页面标明作业、配置、工作流 SHA 和测试检查结果。CI 另执行转换器自测，macOS 与 Linux 也执行 Bash 入口自测。

| 下载名称 | 生成条件及内容 |
| --- | --- |
| `xege-report-<作业名>-<配置>` | 转换成功即上传单文件 `xege-tests.html`，可离线阅读。包括断言失败或漏掉必测项的有效报告 |
| `xege-tests-<作业名>-<配置>` | 失败时另存现有 XML、CTest 与 ccap 日志和该配置的用例产物，沿用 C3 的下载规则 |

若 XML 缺失、损坏或零项，转换步骤报错，不上传旧页面。作业取消或未运行 CTest 时不补造报告。未执行测试的构建和探测不到工具链的 VS2026 作业不计入通过数。托管验收继续核对实际检出的 SHA 和下载内容。

本地用 actionlint 1.7.12 检查四条工作流与展开后的公共步骤，核对最多 11 个配置。执行检查和生成命令，验证正常、进程失败但 XML 通过、缺失必测项、重复、跳过、断言失败、无效或缺失 XML 及空套件。另用 macOS 和 Linux 真实失败 XML 检查转换。托管上传与下载仍待实跑。

### 必测用例检查

Windows 现在检查 40 项，包括[十六组离屏绘图](../WINDOWS.md#绘图目标与分支复测)、输入转换、静音 WAV 定位、摄像头未打开时的行为和无设备帧复制。`native.camera_frame_copy` 只用内存中的 BGRA 数据，在关闭摄像头编译时也要通过。[GUI 作业](../../.github/workflows/windows-native-gui-build.yml)单独使用 `-L '^window$' -LE '^performance$'` 选择窗口用例，随后用 `python -B tests/common/check_ctest.py --windows-gui build-win32-gui/gui.xml` 要求九项各通过一次。对应的本地执行和[覆盖率复测](../WINDOWS.md#windows-覆盖率)分开记录。

第五批加入 `api.path`、`api.text` 及 `visual.alpha`、`visual.clip`、`visual.rotate`、`visual.path`、`visual.text`。三平台共同检查 20 项，macOS 和 Linux 共检查 23 项。按 `api` 筛选不会执行渲染用例，单独用 `-L '^visual$'` 运行。

第四批加入与独立 SDK 共用源文件的 `api.sdk` 和 `native.public_headers_en`、`native.public_headers_zh`。中文与英文头在两个独立目标编译，各自调用 `setinitmode`。三平台还检查 `native.ege_control_focus_contract` 的控件销毁和焦点清理。根项目现用 [`cmake.source_cxx17`](../cmake/README.md#源码标准回归) 单独构建 C++17 库，保留编译错误。独立工程的 `sdk.consumer` 在仓库外运行，不计入源码树的 JUnit 报告。

CI 在执行测试的平台检查 JUnit。macOS 和 Linux 还要求 `native.ege_process_exit_contract`、`native.ege_process_close_contract`、`integration.music` 各执行一次。Windows 的两条退出路径会创建 HWND，只在窗口套件运行。Windows 的音乐程序只编译和链接。

第三批增加 `api.putimage` 和 `api.codec`，共 8 项必测。报告脚本的自动化测试对每个名字分别模拟缺失、重复、禁用、未运行、失败和异常子节点。macOS Debug、Release 的 JUnit 报告中 8 项均各运行一次，检查脚本因存在失败结果返回非零。详见[本机验收记录](../README.md#第三批验收记录)。

[报告检查脚本](check_ctest.py)用 `REQUIRED_CASES` 独立列出[必测项](../README.md#运行公共测试)。每项须恰好有一条 `status="run"` 记录且没有跳过或失败标记。必测项缺失、重复、禁用、跳过、失败或报告不可读时返回非零。可选项仍按各自的 CTest 规则处理。增加必测项时同时更新脚本和[测试矩阵](../native/TEST_MATRIX.md)，运行[脚本测试](test_check_ctest.py)。

只接受 CTest 单份 `<testsuite>` 根元素。`disabled="true"` 即使与 `status="run"` 同时出现，也按禁用拒绝。必测检查与离线 HTML 使用相同规则，不把禁用项计作通过。

在仓库根目录复查，以 macOS Release 为例。先检查 CTest 自身的退出码，再检查实际执行的用例。`--no-tests=error` 只能发现整组为空，不能发现单个用例缺失。

```sh
ctest --test-dir build/mac-tests -C Release --output-on-failure --no-tests=error --output-junit xege-tests.xml
python3 tests/common/check_ctest.py build/mac-tests/xege-tests.xml
python3 -B tests/common/test_check_ctest.py
python3 -B tests/common/test_ctest_report.py
```

本地用 CTest 3.31.8 和 4.1.2 分别生成七组报告。正常运行、仅可选项跳过均通过，缺失、重复、禁用、跳过或失败的必测项都被拒绝。临时改错一个像素后，JUnit 和 `LastTest.log` 均保留坐标和色值，上传路径也匹配这两个文件。托管环境的上传、下载和三平台实跑仍待核对。

### Windows 覆盖率校验

[`windows_coverage.py`](windows_coverage.py) 在调用 `llvm-profdata merge` 前核对本轮单份 CTest `<testsuite>` JUnit 与原始采样。必测项须恰好执行一次，所有用例记录必须具名。禁用、跳过、未运行或带 `<error>` 的记录不能证明实际执行。`status="fail"` 或 `<failure>` 表示真实断言失败时仍保留覆盖率计数，最终流程继续返回 CTest 的失败状态。

采样数量须匹配非 CMake 可执行用例数。每个 `.profraw` 路径还必须存在、为普通文件且长度大于零。检查使用 `lstat`，目录与符号链接不能借由数量检查进入合并。校验失败会在合并前终止，不输出本轮覆盖率结论。运行方法见 [Windows 复跑覆盖率](../WINDOWS.md#复跑覆盖率)。

哈希诊断步骤的 `llvm-cov report -dump` 使用 `--num-threads=1` 单线程输出；该参数仅作用于诊断子命令，采样、汇总和 HTML 生成保持各自设置。

从仓库根目录运行以下自测。用真实临时文件覆盖缺失、空文件与非普通文件，检查无效采样不会触发合并工具，以及真实断言失败仍进入合并并保留 CTest 的失败退出码。

```powershell
python -B tests/common/test_windows_coverage.py
python -B tests/common/test_check_ctest.py
```

2026-12-27，用 `build/win/draw-19c0eb8/final` 的 54 项历史 JUnit 与 50 份采样复核。有效输入在改动前后均被接受。将最后一份替换为临时零字节文件时，旧校验与真实 LLVM 合并均成功，合并产物却与仅使用 49 份采样完全相同。新校验拒绝空文件、缺失路径和目录，也拒绝 `disabled="true"`、错误节点及缺名记录。原始 XML 与全部采样的 SHA-256 保持不变。复核脚本和日志位于 `build/win/audit-7552500/coverage-validation/`。

### 第六阶段 C1 报告检查复核

2026-12-26，macOS arm64、Python 3.12.9。在独立临时目录用合成 XML 调用原检查脚本。按 Windows 的 20 项名单验证 185 次，按 macOS、Linux 的 23 项名单各验证 212 次，共 609 次符合预期。通过切换名单验证脚本逻辑，三平台托管实跑另计。

正常报告和仅可选项跳过返回 0。逐项遗漏、重复、禁用、未运行、失败、缺少状态或带跳过和错误节点均被拒绝。运行 `python3 -B tests/common/test_check_ctest.py` 复查当前平台名单及命令行对有效、破损、缺失和不可读报告的处理。

复查[第五批原始报告](../README.md#第五批验收记录)，macOS Debug、Release 各 37 项中 7 项失败，Linux 33 项中 9 项失败。三份均含全部 23 个必测名，检查脚本都在 `unit.color` 返回 1。历史 XML 未记录检出 SHA，不能替代 C2 或 C3 的托管证据。

### 第六阶段 C2/C3 待验证据

2026-12-26，对开发起点 `82cb1d633f5165546be051a59e56f33ac1862885` 执行 `gh run list --commit`，x-ege/xege 和 yixy-only/xege 均无匹配。C2 仍须按最终候选 SHA 复核。
完整分页查询两仓库返回的 161、18 个产物，均无 `xege-tests-*`。历史提交 `f0dd493b1dfab1ef5c2a2d22111b05dccd3971bc` 的 [Windows](https://github.com/x-ege/xege/actions/runs/51891273654)、[macOS](https://github.com/x-ege/xege/actions/runs/51891273681)、[Linux](https://github.com/x-ege/xege/actions/runs/51891273751) 失败运行均为 attempt 1、产物数 0，且该 SHA 的公共上传 action 路径返回 404。尚无相同上传规则的可下载样本，C3 待验。

### 第六阶段本地回归

2026-12-26，基准代码提交 `7781314`，C++17 Release，排除性能与可见窗口。macOS arm64 通过 30/37，Debian 12 arm64 虚拟机通过 24/33，均无跳过。两份 JUnit 的 23 个必测名均恰好出现一次。与[第五批](../README.md#第五批验收记录)相比，两平台失败用例和断言失败数未变。macOS 的 7 项失败除贴图源码行号外输出一致，Debian 的 `integration.music` 仍缺 `CreateMiniaudioMusicBackend`。报告检查仍拒绝失败记录。

按完整提交 `7781314098dcc92bee3796ad5f90fc7d4a890054` 复查上述两个仓库，均无托管运行，重新枚举的 179 个产物中仍无 `xege-tests-*`。C2、C3 保持待验。

## 验收

按[当前说明](../README.md)构建。在构建目录中执行以下命令。

```sh
ctest -C Release -N -L '^pixel$'
ctest -C Release -L '^unit$' --output-on-failure
ctest -C Release -R '^api\.pixel$' --output-on-failure
ctest -C Release -L '^headless$' --output-on-failure
ctest -C Release -L '^headless$' -j 4 --output-on-failure
ctest -C Release -L '^native$' -L '^headless$' --output-on-failure
```

三平台都应列出并运行全部必测项。单跑、串行、并行结果一致，产物互不覆盖。关闭 `EGE_BUILD_TEST` 时不生成测试目标。

### 第五阶段验收记录

按[第五批验收记录](../README.md#第五批验收记录)核对每份完整 JUnit，macOS 与 Linux 各有 23 项必测，逐项恰好运行一次。Windows 的 20 项均在交叉构建注册清单中。分别加载三个平台的必测名单，报告脚本测试均能识别漏项、重复、禁用、跳过和失败。

macOS arm64 上，新增 7 项在 ASan 与 UBSan 同时启用的 Debug 构建、Xcode Release 和带空格目录的 Ninja Multi-Config Debug、Release 中均只有 `visual.clip`、`visual.rotate` 失败。动态检查无额外诊断。五个渲染进程逐个执行、随机顺序串行、四路并行和两种配置同时运行时，PNG 与同机 Release 逐字节一致。

### 第四阶段验收记录

三平台共同检查 13 项。macOS 和 Linux 再检查两条退出及音乐用例，合计 16 项。按[第四批验收记录](../README.md#第四批验收记录)复核，本机 macOS、Linux 的 JUnit 各项均恰好执行一次，报告脚本因真实失败返回 1。MinGW-w64 使用 CTest 注册清单核对 13 个名字，未以交叉构建代替 JUnit 执行。

macOS arm64 上，头文件、`api.sdk`、控件与两条退出路径、音乐共 9 项，在带空格构建目录的 Ninja Multi-Config Debug 和 Release、Xcode Release 以及库和测试均启用 ASan、UBSan 的 Debug 中全部通过。音乐程序分配置运行。两种生成器的独立 C++14 构建均失败。原生窗口测试与长时间资源增长不在这 9 项中。

### 第三阶段验收记录

macOS arm64 下，两个新增用例单跑结果与全套一致。使用带空格的构建路径和 Ninja Multi-Config 分别运行 Debug 和 Release，再从各自工作目录并发运行两个配置的 `api.codec`。四个输入、两个保存结果和两个错误样本均与单配置构建的文件逐字节一致。此处比对同一环境的重复运行结果，跨平台编解码验收依据仍为[尺寸、布局与像素](../unit/codec/README.md#实现方案)。

Xcode Release 单独构建、运行这两个目标，编解码通过，旋转仍有 19 处断言失败。子项目默认关闭与显式开启测试的结果见[子项目隔离](../cmake/README.md#子项目隔离)。

### 第一阶段验收记录

本地已在 macOS arm64 分别以 Debug 和 Release 运行 20 项测试，x86_64 Release 通过 Rosetta 运行相同 20 项，全部通过。关闭测试重新配置后注册数为零。用临时副本交换两个角点的期望色，Release 返回 1，首个物理坐标为 `(2,2)`，期望 `0xff2010f0`，实际 `0xfff01020`，差异点数为 2。

macOS arm64 Release 的 16 项 `headless` 测试逐个执行、随机顺序串行、四路并行均通过，两轮并行生成的 5 个文件与单跑结果逐字节一致。Ninja Multi-Config 下 Debug 和 Release 分目录写入。开启窗口测试后，`-L '^window$' -N` 单列两项，`headless` 仍只执行这 16 项。

Xcode 生成器的 Release 构建也通过 20 项测试和报告检查。另用[宿主工程](../cmake/README.md#子项目隔离)验证默认不注册 XEGE 测试，显式开启后可单独运行两个公共用例。

[Windows x64 交叉构建](../cmake/README.md#windows-x64-交叉构建)已核对 `-LE performance` 选中 2 项公共用例和 3 项 CMake 检查，`-L performance` 单独选中原有 7 项性能测试。

P1 用分支覆盖报告选择遗漏用例，在支持的工具链上用 ASan、UBSan 复查。P2 从图像分配和文件读写失败开始，记录失败操作序号、错误码和恢复结果。
