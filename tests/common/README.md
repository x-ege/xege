# 测试基础设施与 CI

[对应任务](../CHECKLIST.md#测试基础设施与-ci) · [总规划](../PLAN.md)

支持范围见[平台与工具链](../README.md#平台与工具链)。修改测试依赖时，在该表中区分测试目标、库源码和 SDK 调用方的要求。

## 注册与复用

[顶层构建](../../CMakeLists.txt) 在 `EGE_BUILD_TEST` 下统一注册[公共用例](../unit/CMakeLists.txt)。[Windows 性能程序](../CMakeLists.txt)和[原生后端测试](../native/CMakeLists.txt)仍按平台加入。

1. 在 `tests/unit/<模块>/<模块>_test.cpp` 中包含 `"test_support.h"`。用 `ege_add_module_test(unit color)` 注册纯计算，用 `ege_add_module_test(api pixel)` 注册离屏调用。测试名为 `<类型>.<模块>`，标签为类型、模块和 `headless`，超时 15 秒。
2. [公共辅助代码](test_support.h)提供 `Image`、`EGE_CHECK`、`EGE_CHECK_EQ(实际值, 期望值)` 和 `checkPixels`。用 `return ege_test::finish("测试名")` 返回结果。创建图像或获取缓冲区失败时停止访问，Release 下断言仍生效。
3. 公共用例只链接 `xege`，Windows 显式定义 `EGE_GRAPH_NO_LIB`。直接创建 `PIMAGE` 并传给绘图接口，避免 GDI 的 `initgraph` 创建窗口。`EGE_HEADLESS=1` 只用于支持它的原生全局画布测试。
4. `std::filesystem` 产物处理留在[原生辅助代码](../native/test_support.h)，公共测试按 C++11 编写。

## 隔离和诊断

每个 CTest 用例在独立进程运行，进程内的多个场景各自创建图像、还原改动的绘图状态。公共用例只输出诊断，不写文件。`checkPixels` 按行比较整图，打印场景、首个物理坐标、ARGB32 期望值、实际值和差异点数。

原生用例通过 `ege_test::artifacts()` 创建 `<构建目录>/test-artifacts/<配置>/<测试名>/`，直接运行可执行文件也使用该路径。只读样本留在模块目录。同一配置下重复运行同一个测试会更新它自己的文件，要保留两轮输出时使用不同构建目录。

`native` 标签标识原生套件。`headless` 包含公共用例和无需窗口、设备的原生用例。窗口用例标记 `window`，Linux 虚拟摄像头标记 `virtual`，均须单独启用。按模块筛选时可加第二个 `-L '^headless$'` 限定运行条件。

## 持续集成

| 平台 | 现有入口 | 接入时检查 |
| --- | --- | --- |
| Windows | [MSVC](../../.github/workflows/msvc-build.yml)、[MinGW](../../.github/workflows/mingw-windows-build.yml) | 保留 `-LE performance`，两条运行测试的工作流均须实际执行公共用例 |
| macOS | [Core Graphics](../../.github/workflows/macos-native-coregraphics-build.yml) | Debug、Release 保留原生契约，默认不出现窗口或权限提示 |
| Linux | [Cairo](../../.github/workflows/linux-native-cairo-build.yml) | 公共用例可在无显示服务时独立运行，保留 Xvfb 和虚拟 V4L2 验收 |

CI 对照[测试矩阵](../native/TEST_MATRIX.md)检查公共测试名，漏注册、必测项跳过或测试失败均须报告。上传失败用例的日志和对应目录，记录重跑命令。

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

三平台都应列出并运行 `unit.color`、`api.pixel`。单跑、串行、并行结果一致，产物互不覆盖。关闭 `EGE_BUILD_TEST` 时不生成测试目标。

本地已在 macOS arm64 分别以 Debug 和 Release 运行 20 项测试，x86_64 Release 通过 Rosetta 运行相同 20 项，全部通过。关闭测试重新配置后注册数为零。用临时副本交换两个角点的期望色，Release 返回 1，首个物理坐标为 `(2,2)`，期望 `0xff2010f0`，实际 `0xfff01020`，差异点数为 2。

macOS arm64 Release 的 16 项 `headless` 测试逐个执行、随机顺序串行、四路并行均通过，两轮并行生成的 5 个文件与单跑结果逐字节一致。Ninja Multi-Config 下 Debug 和 Release 分目录写入。开启窗口测试后，`-L '^window$' -N` 单列两项，`headless` 仍只执行这 16 项。

P1 用分支覆盖报告选择遗漏用例，在支持的工具链上用 ASan、UBSan 复查。P2 从图像分配和文件读写失败开始，记录失败操作序号、错误码和恢复结果。
