# XEGE 测试开发总规划

[任务清单](CHECKLIST.md) · [当前运行方法](README.md) · [原生测试矩阵](native/TEST_MATRIX.md) · [26.12 发版计划](../docs/26.12/26.12%20Release%20Plan.md)

26.12 优先保证同一段 `graphics.h` 绘图代码在 Windows GDI、macOS Core Graphics 和 Linux Cairo 上符合公开约定。最小验收流程是创建离屏图像、写入像素、绘制图元、保存图片、重新加载并核对内容。另用独立程序检查公开头文件、链接和退出行为。

## 支持范围

平台、系统版本、编译器和 C++ 标准统一维护在[测试说明](README.md#平台与工具链)。macOS 最低部署目标为 11.0，Windows 和 Linux 分别核对历史支持范围和当前运行环境。测试程序、独立源码构建与 SDK 调用程序统一使用 C++17，分别核对编译命令、链接和运行结果。

## 开发顺序与模块索引

| 批次 | 模块开发文档 | 本批验收结果 |
| --- | --- | --- |
| 1 | [测试基础设施与 CI](common/README.md) | 三平台能按名运行同一条离屏用例，失败日志能定位到具体输入 |
| 2 | [颜色](unit/color/README.md)、[像素与视口](unit/pixel/README.md)、[图像生命周期](unit/image/README.md)、[基础图元](unit/primitives/README.md)、[基础工具](unit/utility/README.md) | 用已知数值和小画布核对结果，固定视口裁剪的最小复现 |
| 3 | [贴图与混合](unit/putimage/README.md)、[图像编解码](unit/codec/README.md) | 验证贴图范围和通道，独立样本与保存回读均通过 |
| 4 | [构建与 SDK 兼容性](cmake/README.md)、[控件与进程退出](integration/lifecycle/README.md)、[音乐接口](integration/music/README.md) | 源码构建和 SDK 调用分别有结果，退出、销毁和 Linux 链接有独立回归 |
| 5 | [路径与变换](unit/path/README.md)、[文字排版](unit/text/README.md)、[渲染参考图](visual/README.md) | 五类场景有经核对的参考图和候选版对比记录 |
| 6 | [模块划分](../spec/capability-map.md)、[实施计划](../tasks/plan.md)、[CI 验收](common/README.md#持续集成)、[性能专项](tests/README.md) | 同一候选版本有三平台测试记录，性能数据单独归档 |

首批用 `unit.color` 和 `api.pixel` 验证公共入口。第二批继续使用 [`8×8` 视口场景](unit/pixel/README.md#已复现的差异)复现单点裁剪和关闭裁剪的问题，修复后用相同输入复测。兼容性和进程退出可与绘图用例并行开发。

## 代码和文档放在哪里

- 按功能查找测试。`tests/unit/<模块>/` 下的 `README.md` 记录设计、样本、开发步骤及验收标准。新增测试源码和专用小样本与它放在一起。任务状态只更新[清单](CHECKLIST.md)。
- 按测试类型运行。同一模块的独立计算用 `unit` 标签，调用公开接口验证库行为用 `api`。需要窗口、设备或子进程的流程单独注册，避免普通图像测试触发 `initgraph`。
- 复用[公共断言](common/test_support.h)，原生后端专用逻辑放在 [tests/native](native/CMakeLists.txt)。保留原有 CTest 名称及后端专属断言，迁移时核对覆盖范围，避免同一场景维护两份期望。
- 构建与链接检查放在 `cmake/`，多组件流程放在 `integration/`，候选画面对比放在 `visual/`。历史 Windows 性能程序沿用 `tests/tests/`。公共辅助代码仅在多个模块确有相同需要时提取。
- 继续使用 CMake 3.13 兼容的 CTest 入口。测试依赖限于测试目标，保持 SDK 的头文件、ABI、语言标准和运行时依赖不变。

## 如何判定结果

| 对象 | 判定方法 | 失败时至少保留 |
| --- | --- | --- |
| 整数、错误码、资源状态 | 按公开约定精确比较，失败后检查对象能否继续使用 | 输入、调用顺序、期望和实际值 |
| 原始像素、无损复制、裁剪区外背景 | 对比规定的通道，小图逐点检查，区外零改动 | 坐标、通道、两侧像素值 |
| 浮点几何、插值、量化 | 每个用例写明单位、参考算法和误差上限，拒绝非有限值 | 最大偏差及发生位置 |
| 字形、抗锯齿、系统窗口 | 自动检查范围与布局，按平台复核参考图或实机行为 | 系统、后端、字体、缩放、实际画面 |

期望值来自手算样本、独立文件或已审核的参考图。遇到手册、旧版和当前实现不一致时，保留最小复现，记录分歧，明确兼容要求后再固定预期。模块文档中新增的数值界限只用于指定样本，不扩展为全库精度承诺。

## 何时可以勾选

模块文档中 `native.*` 为原生测试名，注册平台与窗口开关见[测试矩阵](native/TEST_MATRIX.md)，可在对应的构建目录用 `ctest -C Release -R '^native\.ege_raster_image_contract$' --output-on-failure` 单独运行。用 `ctest -C Release -L '^pixel$' --output-on-failure` 选取标有 `pixel` 的用例。

1. 从模块文档的现有测试入口开始。新用例接入后，先用 `ctest -N` 核对注册，再单独运行并跑相关套件。选中零项、仅完成链接或跳过都不能证明运行通过。
2. 在测试矩阵或关联的 CI、PR 中记录候选版本、平台与架构、编译器、配置、测试名、结果及产物位置。平台专属能力标明适用范围和理由。
3. 三平台公共项须有相同输入和判定规则的执行结果。交叉编译只记构建结果，macOS 通用库的链接检查与 Intel、Apple Silicon 实机结果分别记录。
4. 满足该行验收范围后更新清单。窗口与候选包沿用 [#403](https://github.com/x-ege/xege/pull/403) 的记录，发版结论仍以发版清单为准。

## 后续扩展

P1 先做 CI 差异图、分支覆盖分析和动态检查。P2 再覆盖可控的资源分配失败、I/O 故障、长时间运行和更多设备组合。缺陷回归参考 [SQLite 的边界与回归测试](https://www.sqlite.org/testing.html)，公开接口独立程序和按标签筛选参考 [libcurl 测试](https://everything.curl.dev/internals/tests/libcurl.html)与 [curl 用例组织](https://everything.curl.dev/internals/tests/file-format.html)。

新功能有稳定接口后再建模块目录。渲染后端复用离屏场景，动画使用指定时间点，游戏逻辑使用固定步长和可回放输入，音视频处理使用已知样本与时间戳。当前仅覆盖已发布或列入 26.12 的接口，不预建引擎、时钟或设备模拟框架。
