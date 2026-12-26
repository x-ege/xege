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

独立睡眠样本在 10 秒后被父脚本判失败，但本机 CMake 3.31.8 留下了仍存活的样本进程，验证时已清理。父脚本不能保证清理任意超时程序。随后将测试子程序的初始化、主动关闭和全局析构分别替换为挂起，三份副本均在约 8.03 秒由自身看门狗返回失败码 1，核对 PID 已不存在。调用程序级 ASan、UBSan 复查控件和两条退出路径通过。所链接的第三批库未插桩，Apple ASan 不支持的 LeakSanitizer 未验收。记录在 `build/phase4-sol-life/{timeout-recheck,watchdog-verification}.log`。

macOS arm64 Release 按 `-L '^lifecycle$'` 运行，控件和两条退出路径全部通过，两个子进程都返回 42。Windows x64 使用 MinGW-w64 GCC 16.2 交叉链接，默认注册 1 个控件用例，开启窗口测试后共 3 个生命周期用例。Windows 实跑、真实窗口关闭、长期资源增长仍待验收。

实机沿用 [#403](https://github.com/x-ege/xege/pull/403) 的窗口结果。按 [#306](https://github.com/x-ege/xege/issues/306) 关闭后换样式重开，再分别拖动窗口边缘和调用 `resizewindow`。核对新样式、画布尺寸、重绘和关闭后的进程状态。

P2 在同一进程内分批重复构造、换父和销毁。预热后在相同静止点记录存活对象、线程和句柄。持续增长时保留分批数据及最小复现，单次内存峰值只作诊断线索。
