# XEGE 26.12 第六阶段能力地图

模块边界、依赖和顺序已确认。对应[测试总规划](../tests/PLAN.md#开发顺序与模块索引)，任务状态见[任务清单](../tests/CHECKLIST.md)。

| 模块 ID | 职责 | 依赖 |
| --- | --- | --- |
| [`ci-acceptance`](SPEC-ci-acceptance.md) | 核对同一候选版本在三平台的 CI 记录、必测结果和失败产物 | 无 |
| [`offscreen-benchmark`](SPEC-offscreen-benchmark.md) | 测量 1080p、4K 整图复制和 Alpha 混合的耗时与峰值内存 | 无 |
| [`window-benchmark`](SPEC-window-benchmark.md) | 测量真实窗口刷新耗时、帧率与峰值内存，记录显示环境 | 无 |
| [`performance-baseline`](SPEC-performance-baseline.md) | Windows 同机比较 v25.11，macOS 和 Linux 分别建立原生基线，归档和复核差异 | `offscreen-benchmark`、`window-benchmark` |

前三项并行，基线汇总使用两项性能测量的结果。统一使用 C++17，性能测量独立于 CI 正确性检查。库实现和公开头文件保持不变。
