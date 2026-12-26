# 测试基础设施与 CI

[对应任务](../CHECKLIST.md#测试基础设施与-ci) · [总规划](../PLAN.md)

支持范围见[平台与工具链](../README.md#平台与工具链)。修改测试依赖时，在该表中区分测试目标、库源码和 SDK 调用方的要求。

## 注册与复用

[顶层构建](../../CMakeLists.txt) 已在 `EGE_BUILD_TEST` 下启用 CTest。[Windows 测试目录](../CMakeLists.txt) 直接链接 Win32 库，[原生测试目录](../native/CMakeLists.txt) 目前只处理 Core Graphics 和 Cairo。公共用例应从顶层测试分支单独接入 `tests/unit`，沿用 `xege` 目标提供的编译和链接依赖。

1. 先在三个后端用显式 `PIMAGE` 运行一个像素用例。GDI 的 `initgraph` 会创建窗口，公共用例直接使用 `newimage`。`EGE_HEADLESS=1` 只用于支持它的原生全局画布测试。
2. 从 [test_support.h](../native/test_support.h) 复用 `Image`、`EGE_CHECK` 和 `finish`。断言在 Release 下仍须生效。创建图像或获取缓冲区失败后终止当前用例，避免继续解引用。
3. 将 `std::filesystem` 产物处理与基础断言分开，避免纯计算测试依赖 C++17。Windows 显式链接 `xege` 时沿用 `EGE_GRAPH_NO_LIB`，避免头文件自动链接其他安装版本。
4. 新测试按 `<类型>.<模块>` 命名，需要时追加场景名。用模块目录名、类型和运行条件做标签。例如 `api.pixel` 标记为 `api`、`pixel`、`headless`。原有 `native.*`、`cmake.*` 和 `performance` 入口保留。

## 隔离和诊断

每例创建自己的图像、还原改动的绘图状态。修改进程级状态的用例使用独立进程。文件写入构建目录下的 `test-artifacts/<配置>/<测试名>/`，只读样本留在模块目录。像素失败打印场景、坐标、输入格式、期望值、实际值和差异点数，必要时保存实际图。

## 持续集成

| 平台 | 现有入口 | 接入时检查 |
| --- | --- | --- |
| Windows | [MSVC](../../.github/workflows/msvc-build.yml)、[MinGW](../../.github/workflows/mingw-windows-build.yml) | 保留 `-LE performance`，两条运行测试的工作流均须实际执行公共用例 |
| macOS | [Core Graphics](../../.github/workflows/macos-native-coregraphics-build.yml) | Debug、Release 保留原生契约，默认不出现窗口或权限提示 |
| Linux | [Cairo](../../.github/workflows/linux-native-cairo-build.yml) | 公共用例可在无显示服务时独立运行，保留 Xvfb 和虚拟 V4L2 验收 |

CI 对照[测试矩阵](../native/TEST_MATRIX.md)检查公共测试名，漏注册、必测项跳过或测试失败均须报告。上传失败用例的日志和对应目录，记录重跑命令。

## 验收

按[当前说明](../README.md)构建。在构建目录中执行，以下 `pixel` 筛选命令供公共用例注册后使用。

```sh
ctest -C Release -N -L '^pixel$'
ctest -C Release -R '^api\.pixel$' --output-on-failure
ctest -C Release -L '^headless$' --output-on-failure
ctest -C Release -L '^headless$' -j 4 --output-on-failure
```

三平台都应列出并运行 `api.pixel`。单跑、串行、并行结果一致，产物互不覆盖。用已知裁剪缺陷或临时改错一个期望值验证 Release 会返回失败，恢复后复跑。关闭 `EGE_BUILD_TEST` 时不生成测试目标。

P1 用分支覆盖报告选择遗漏用例，在支持的工具链上用 ASan、UBSan 复查。P2 从图像分配和文件读写失败开始，记录失败操作序号、错误码和恢复结果。
