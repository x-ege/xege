# 控件与进程退出

[对应任务](../../CHECKLIST.md#控件与进程退出) · [总规划](../../PLAN.md)

## 实现方案

沿用[控件焦点测试](../../native/ege_control_focus_contract_test.cpp)，保留脱离、换父和中间节点销毁的原有断言。每例重新构造控件树，开始和结束时核对全局根与焦点是否残留。例间发现残留时不再构造下一棵树。叶节点销毁后若焦点仍悬空，先记录失败再清空，保障其余存活对象的析构。按[控件实现](../../../src/egecontrolbase.cpp)检查可达性，不通过已释放指针读取状态。

| 操作 | 验收标准 |
| --- | --- |
| 将有焦点的子树从根移除 | 子树内部关系保留，全局焦点清空 |
| 在同一棵树内换父节点 | 焦点仍指向原来可达的控件 |
| 销毁中间节点 | 仍存活的子节点交由原上级管理，焦点仍可达 |
| 销毁获得焦点的叶节点 | 焦点清空，父节点的增删回调计数归零，随后遍历更新仍可完成 |
| 销毁根节点，焦点分别位于根自身和后代 | 旧根和焦点均清空，存活子树从旧根脱离且内部关系保留 |
| 旧子树仍存活时再创建一棵树 | 新根不收养旧子树，模拟鼠标按下后新叶节点获得焦点与捕获状态。销毁后全局状态再次清空 |

控件构造不调用 `initgraph`，Windows 的图像缓冲使用离屏 GDI。三个平台默认注册 `native.ege_control_focus_contract`，超时 15 秒。macOS arm64 和 Debian 12 x86_64 虚拟机均通过，MinGW-w64 Windows x64 已交叉链接。临时改错叶节点移除计数与新树焦点期望，两个反例均返回失败。

进程退出沿用[子程序](../../native/ege_process_exit_contract.cpp)和[退出码检查](../../native/assert_process_exit.cmake)，分别注册两条独立路径：

| CTest 名称 | `EGE_EXIT_MODE` / 子程序参数 | 验收标准 |
| --- | --- | --- |
| `native.ege_process_exit_contract` | `return`，也是省略参数时的行为 | 初始化 16×16 画布后直接从 `main` 返回 42 |
| `native.ege_process_close_contract` | `closegraph` | 初始化相同画布，主动 `closegraph` 后从 `main` 返回 42 |

子程序先核对画布尺寸和像素缓冲，再逐行输出并刷新初始化、关闭和返回阶段。父脚本核对退出码 42、必需阶段及其先后顺序，并输出状态、秒级耗时与完整标准输出/错误。每项 CTest 沿用 15 秒上限，脚本的子进程上限为 10 秒。子程序另有一个不捕获对象的分离线程，8 秒后直接 `_Exit(1)`。它覆盖初始化、主动关闭与全局析构卡住，不等待输出锁，正常退出也不等待该线程。不用 shell 或 `cmake -E env` 包裹子程序。意外返回零、异常退出、超时和缺失或乱序的进度均判失败。

退出用例由脚本设置 `EGE_HEADLESS=1`，Core Graphics 和 Cairo 会绕过原生窗口。Windows 不识别该离屏开关，`INIT_HIDE` 仍创建 HWND 和 UI 线程，故两条退出用例只在 `EGE_ENABLE_WINDOW_TESTS=ON` 时注册为 `window;lifecycle` 并串行执行。

## 验收方式

在 macOS 或 Linux 构建目录运行：

```sh
ctest -R '^native\.ege_(control_focus|process_exit|process_close)_contract$' --output-on-failure
```

Windows 默认仅选中控件用例，调用 `initgraph` 的两条路径按窗口测试执行。检查 `ctest -N` 中的注册数量，记录每项子进程状态、耗时和最后完成的步骤。脚本仍接受仅传 `EGE_EXIT_PROGRAM` 的旧调用，默认检查直接返回路径。传 `-DEGE_EXIT_MODE=closegraph` 检查主动关闭路径。

2026-12-26 本机以 macOS arm64、AppleClang 17、C++17、Release 断言有效的配置，手动链接第三批 Core Graphics 库，控件与两条离屏退出路径通过。退出程序另以 C++11 编译，两条路径同样通过。临时改错叶节点移除计数与新树焦点期望均返回失败。退出脚本能拒绝零退出码、异常终止、缺失/乱序进度、无效参数和缺失程序。常规与反向记录在 `build/phase4-sol-life/verification.log`。

独立睡眠样本在 10 秒后被父脚本判失败，但本机 CMake 3.31.8 留下了仍存活的样本进程，验证时已清理。父脚本不能保证清理任意超时程序。随后将测试子程序的初始化、主动关闭和全局析构分别替换为挂起，三份副本均在约 8.03 秒由自身看门狗返回失败码 1，核对 PID 已不存在。另外对第四批库和测试一起启用 ASan、UBSan，控件和两条退出路径通过。LeakSanitizer 未验收。记录在 `build/phase4-sol-life/{timeout-recheck,watchdog-verification}.log`。

macOS arm64 Release 和 Linux x86_64 虚拟机选择 `-L '^lifecycle$' -L '^headless$'`，控件和两条退出路径全部通过，两个子进程都返回 42。Windows x64 使用 MinGW-w64 GCC 16.2 交叉链接，默认注册 1 个控件用例，开启窗口测试后还会注册两条退出路径和窗口重开。

## 窗口重开和候选版对照

显式配置 `EGE_ENABLE_WINDOW_TESTS=ON` 后，在相应桌面或 Xvfb 中运行 `ctest -C Release -R '^native\.ege_window_reopen_contract$' -V`。用例串行运行，限时 15 秒。macOS 不激活应用，缺少 WindowServer 会话时返回 77，须另行验收。

[重开用例](../../native/ege_window_reopen_contract.cpp)复现 [#306](https://github.com/x-ege/xege/issues/306) 的最小序列。创建默认的 160×120 窗口，调用 `closegraph` 后改用 `INIT_NOBORDER` 重开同尺寸窗口。Windows 检查 `WS_CAPTION`，macOS 检查标题栏样式，X11 检查客户端 `_MOTIF_WM_HINTS` 的装饰请求。两次都检查右下角像素。即使样式不符也继续调用 `resizewindow(192, 144)`，复查画布尺寸和新右下角，最后关闭窗口。

2026-12-26，源码库与 [#403](https://github.com/x-ege/xege/pull/403) 的[候选 SDK](../../cmake/README.md#第四批实包记录) 各自链接相同测试源码。另用临时副本只执行首次无边框创建作为对照。[候选分支的完整重开测试](https://github.com/x-ege/xege/blob/3a03bff935bcaad1284dcbb40c40b703bc0a9804/tests/native/public_reinitialize_window.cpp)还验证隐藏、置顶和第三次恢复默认样式，Linux 先检查 X11 原生调整尺寸。这里单独判断边框，避免前面的失败遮蔽 #306。

| 平台 | 当前分支 | 候选 SDK，`3a03bff` |
| --- | --- | --- |
| macOS 15.7.9 arm64，AppleClang 17 | 第一次直接无边框成功。重开时仍有标题栏，只有样式断言失败。原有窗口和公开关闭回调用例通过 | arm64 及 Rosetta x86_64 均通过重开用例和候选分支的完整测试，两条退出路径也都返回 42 |
| Debian 12 x86_64 虚拟机，GCC 12.2，Xvfb | 直接无边框成功。重开时缺少无边框请求，只有样式断言失败。原有 Xlib 窗口测试通过 | 重开用例和候选分支的完整测试通过，两条退出路径都返回 42 |
| Windows 11，MSVC v143 x64、Win32 和 MinGW-w64 x64，2026-12-27 | 开启窗口测试后，x64 的普通重开、主动调整尺寸、焦点和两条退出路径均通过。另一个完整用例偶发缺少成功标志 | 三种配置均通过普通重开、主动调整尺寸和两条退出路径。用后来加入回调重建的用例检测旧 SDK 时超时，见[窗口对照](../../WINDOWS.md#独立-sdk) |

两个平台的源码库在换样式失败后均完成调整尺寸、写入、读回及关闭。Xvfb 不提供桌面窗口管理器，画布读回也不能确认屏幕上没有残影。发版清单中的 [Win32 窗口作业](https://github.com/x-ege/xege/actions/runs/51830632711)和 [Linux 原生作业](https://github.com/x-ege/xege/actions/runs/51830632723) 属于先前的验收记录，不计入本分支通过数。

## 系统调整尺寸与主动调整尺寸

[尺寸用例](../../native/ege_window_resize_contract.cpp)由 AppKit 的 `setContentSize` 或 X11 的 `XResizeWindow` 触发原生尺寸事件。与重开用例分进程运行，关闭窗口测试时不注册。Windows 的默认窗口没有相同的原生尺寸回调，只在重开用例验证主动 `resizewindow`。在相应窗口环境执行 `ctest -C Release -R '^native\.ege_window_resize_contract$' -V`。

参照 [#403 的尺寸测试](https://github.com/x-ege/xege/blob/3a03bff935bcaad1284dcbb40c40b703bc0a9804/tests/native/public_reinitialize_window.cpp#L74)，在黑色画布的 `(12,12)` 写入 `0x336699` 并读回。系统从 160×120 放大到 240×160 后，最多等待 2 秒处理事件。未重新绘制时，原标记应保留，新增区域的 `(200,120)` 应为黑色。再写入并读回标记，调用 `resizewindow(256,192)`，核对新尺寸和主动清屏。两次检查分别建立初始状态。

当前分支在 macOS arm64 和 Linux Xvfb 上收到新尺寸后，原位置变成黑色。新增区域、重新写入和主动清屏通过。#403 的候选 SDK 在同机 arm64、Rosetta x86_64 和 Linux Xvfb 均通过这两组检查。Linux 上另用候选分支的完整测试核对实际显示像素，当前源码库在尺寸检查阶段失败，候选 SDK 通过。

实机沿用 [#403](https://github.com/x-ege/xege/pull/403) 的窗口结果。按 [#306](https://github.com/x-ege/xege/issues/306) 关闭后换样式重开，再分别拖动窗口边缘和调用 `resizewindow`。核对新样式、画布尺寸、重绘和关闭后的进程状态。

P2 在同一进程内分批重复构造、换父和销毁。预热后在相同静止点记录存活对象、线程和句柄。持续增长时保留分批数据及最小复现，单次内存峰值只作诊断线索。
