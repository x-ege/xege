# 控件与进程退出

[对应任务](../../CHECKLIST.md#控件与进程退出) · [总规划](../../PLAN.md)

## 实现方案

沿用[控件焦点测试](../../native/ege_control_focus_contract_test.cpp)，每例重新构造根、父、子三级控件。按[控件实现](../../../src/egecontrolbase.cpp)检查可达性，不通过已释放指针读取状态。

| 操作 | 验收标准 |
| --- | --- |
| 将有焦点的子树从根移除 | 子树内部关系保留，全局焦点清空 |
| 在同一棵树内换父节点 | 焦点仍指向原来可达的控件 |
| 销毁中间节点 | 仍存活的子节点交由原上级管理，焦点仍可达 |
| 销毁获得焦点的叶节点 | 焦点清空，父节点不再引用该叶节点 |
| 销毁根节点，再创建一棵树 | 旧根和焦点均清空，新树能独立获得焦点 |

进程退出沿用[子程序](../../native/ege_process_exit_contract.cpp)和[退出码检查](../../native/assert_process_exit.cmake)。分别验证主动 `closegraph` 和直接从 `main` 返回。父进程核对退出码 42，沿用 15 秒超时。意外返回零、异常退出、超时或残留进程均判失败。

## 验收方式

在 macOS 或 Linux 构建目录运行 `ctest -R '^native\.ege_(control_focus|process_exit)_contract$' --output-on-failure`。Windows 先独立运行控件用例，调用 `initgraph` 的流程按窗口测试执行。记录子进程状态、耗时和最后完成的步骤。

实机沿用 [#403](https://github.com/x-ege/xege/pull/403) 的窗口结果。按 [#306](https://github.com/x-ege/xege/issues/306) 关闭后换样式重开，再分别拖动窗口边缘和调用 `resizewindow`。核对新样式、画布尺寸、重绘和关闭后的进程状态。

P2 在同一进程内分批重复构造、换父和销毁。预热后在相同静止点记录存活对象、线程和句柄。持续增长时保留分批数据及最小复现，单次内存峰值只作诊断线索。
