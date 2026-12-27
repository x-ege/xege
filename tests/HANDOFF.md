# XEGE 26.12 测试交接

[任务清单](CHECKLIST.md) · [总规划](PLAN.md) · [按平台构建](README.md) · [发版工作清单](../docs/26.12/26.12%20Release%20Plan.md)

2026-12-27 更新见 [Windows 原生验证](WINDOWS.md)。已复核 `e0673600`、两个 SDK、真实桌面窗口和五幅 GDI 参考图。原分支仍有六项稳定失败，窗口重建还出现过成功输出缺失。下面保留前一轮交接时的结果，联合验证不替代候选提交的 CI。

2026-12-26 复核 `chore_unittest` 的 `4875f22`，比较起点为 `upstream/master` 的 `a590854`，覆盖发版规划和六批测试。分支比当时的远端同名分支多 44 个提交，换工作区先确认 `git rev-parse HEAD`。六批已有测试入口，发版验收仍被阻塞。进度只维护在任务清单，汇总行和子项不能累加为独立缺陷数。

## 接手顺序

1. 库源码构建、测试程序及 SDK 调用均用 **C++17**。历史记录中的旧标准不用于新验收。改测试时保留原期望和容差，缺陷登记在本机 Obsidian 的 `Issues/XEGE/`，先按模块和现象查重。库修复另行处理。
2. 先按名称复现，再运行相关模块和全套。通过后才勾选对应范围，同步模块 README，保留配置、执行数、退出状态和失败证据。跨平台项须有三平台对应结果。
3. 复核[候选提交与失败产物](../tasks/todo.md#托管证据)。截至本次复查，两个仓库均未查到 `4875f22` 的运行，所列 201 个产物中没有 `xege-tests-*`。补齐同一候选 SHA 的托管作业，并分别下载三平台真实失败样本。历史 #403 SDK 只代表对应构建。
4. 按[实机验收步骤](../tasks/todo.md#实机验收与归档)补齐性能记录。Windows 已取得两版的离屏与 1080p 窗口数据，仍缺 4K 窗口和独立呈现观测。Mac 工作区仅 1728×1015 逻辑点，窗口两档跳过。Xvfb 只验证流程。

## 本地复跑

以下是本轮 macOS arm64 的无窗口配置。要求 Ninja 和支持 JUnit 的 CTest，本机使用 3.31.8。从仓库根目录执行，采用独立构建目录，避免覆盖前轮证据。

```sh
cmake -S . -B build/check -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DEGE_ENABLE_CPP17=ON -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_CXX_EXTENSIONS=OFF \
  -DEGE_BUILD_TEST=ON -DEGE_BUILD_DEMO=OFF -DEGE_BUILD_TEMP=OFF \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_ENABLE_CAMERA_TESTS=OFF \
  -DEGE_ENABLE_WINDOW_TESTS=OFF -DEGE_ENABLE_PERFORMANCE_TESTS=OFF
cmake --build build/check --parallel 4
ctest --test-dir build/check -C Release -N
ctest --test-dir build/check -C Release -R '^api\.codec$' --no-tests=error --output-on-failure
ctest --test-dir build/check -C Release -j 4 -LE '^performance$' --no-tests=error \
  --output-on-failure --output-junit xege-tests.xml
```

将单项的 `-R` 参数换成 `-L '^pixel$'` 可跑像素模块，`-L '^unit$'` 只跑纯计算，`-L '^api$'` 只跑公开接口，`-L '^visual$'` 只跑画面。标签可交叉。本轮 macOS 分别选中 5、2、8、5 项，`-L '^(unit|api)$'` 合计 10 项。`-L '^headless$'` 选中 33 项，遗漏没有这个标签的四项原有构建契约。旧版 CTest 用 `cmake -E chdir build/check ctest`，先用 `-N` 核对选中数。

记录 CTest 退出码后，用 `python3 -B tests/common/check_ctest.py build/check/xege-tests.xml` 复核完整报告。Windows 必测 20 项，macOS、Linux 各 23 项。单跑结果不送全套检查器。脚本自测分别运行 `python3 -B tests/common/test_check_ctest.py` 和 `python3 -B tests/performance/test_summary.py`。

## 已知失败

macOS arm64 本轮 Release 实跑 30/37 通过，7 项失败输出与上一轮一致。Debian 12 arm64 虚拟机沿用 `7781314` 的 24/33 通过记录，后续至 `4875f22` 只有文档改动。两份报告均无跳过。相同原因可同时影响模块测试和渲染场景。

| 用例 | 定位依据 |
| --- | --- |
| [unit.color](unit/color/README.md) | 灰 128 的 HSL 饱和度和亮度超差 |
| [api.pixel](unit/pixel/README.md)、[visual.clip](visual/README.md) | 非零原点下单点与批量写入边界不一致，视口外的保护点被改写 |
| [api.image](unit/image/README.md) | 调整尺寸后保留旧视口和裁剪开关 |
| [api.putimage](unit/putimage/README.md)、[visual.rotate](visual/reference/README.md) | 旋转与缩放内点漏绘，分别有 19、7 处断言失败 |
| [unit.utility](unit/utility/README.md) | LP64 下四组有界随机数均为零 |
| [api.primitives](unit/primitives/README.md) | Linux Cairo 圆与椭圆有 22 处断言失败 |
| [integration.music](integration/music/README.md) | Linux 链接缺少 `CreateMiniaudioMusicBackend`，状态断言未运行。Windows 默认只链接 |

另查[编解码](unit/codec/README.md)的两项 UBSan 诊断和[窗口回归](integration/lifecycle/README.md)的样式、尺寸问题。默认 Xvfb 最后一个客户端断开时有初始化失败记录，窗口基准保持几何查询连接。普通 Release 通过不能关闭这些问题。

## 审查记录

### Standards

- 整体沿用 CMake 与 CTest、模块目录及独立进程，比较范围未改 `src/`、`include/`。本轮 macOS 的 31 条测试编译命令均使用 `-std=c++17`，`git diff --check upstream/master...HEAD` 通过。
- 已移除测试目录的 `Attach` 覆盖，沿用[根配置](../.clang-format)与[窗口规格](../spec/SPEC-window-benchmark.md#命令目录与风格)。63 个测试源码和头文件均通过[格式检查](common/README.md#格式检查)。格式化前后，macOS arm64 的 37 项和 Debian 12 arm64 虚拟机的 33 项状态均相同，去掉源码行号后失败输出一致。MinGW-w64 Windows x64 交叉构建通过，20 个必测用例均已注册。

### Spec

- 已修复[本地入口](common/README.md#本地测试入口)零项仍返回成功的问题。先用 `bash tasks.sh --list-tests` 确认目录和标签，再用 `--test-module pixel` 或 `--test-case api.codec` 运行。自选构建目录加 `--build-dir build/check`。`--target` 只选择构建目标。绕过脚本直接执行 CTest 时仍要检查非空。
- [CI](common/README.md#持续集成) 已接入 `xege-report-<作业名>-<配置>`，解压后打开 `xege-tests.html`。失败诊断包仍为 `xege-tests-<作业名>-<配置>`。C2、C3 仍需核对托管运行、报告与下载的失败诊断。保留 `Testing/Temporary/Last*.log` 和 `test-artifacts/<配置>/`，新一轮可能覆盖它们。性能 CSV 与[汇总](tests/README.md#b1-汇总与复核)独立归档。
- [本地中文报告](common/README.md#中文离线报告)现由 Python 标准库自动生成，无需安装额外的包。macOS arm64 与 Debian 12 arm64 虚拟机分别实跑 37 项、33 项，仍为 7 项、9 项失败，均保留退出码 8。两份报告均已离线验证标签和日志筛选、展开详情、五组图片及窄屏显示。本机构建结果位于 `build/phase7/{mac,arm-linux}/xege-tests.html`。

本机留档位于 `build/unittest-audit-4875f22/`。其中 `commits.txt` 为 60 条提交明细，`mac/xege-tests.xml` 为本轮原始报告，`index.html` 为中文离线审查页，使用自定义模板和两套带来源标记的数据。Linux 原始报告在 `build/phase6/arm-linux/recheck/xege-tests.xml`。这些构建产物不随 Git 分发。
