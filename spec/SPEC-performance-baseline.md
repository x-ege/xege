# 性能基线与回退复核规格 V1

[能力地图](capability-map.md) · `performance-baseline` · 已批准

## 目标与技术栈

发版人员能从[离屏](SPEC-offscreen-benchmark.md)和[窗口](SPEC-window-benchmark.md)原始数据复算结果，在 Windows 同机比较 `v25.11` 与候选版，为 macOS、Linux 各自保存首版原生基线。被测程序统一用 C++17、Release、CMake 3.13+。本地汇总只依赖 Python 3 标准库，不增加 SDK 或日常构建依赖。

## 命令、目录与风格

从仓库根目录核对源码版本。运行[自测](../tests/performance/test_summary.py)，再用[汇总程序](../tests/performance/summary.py)读取同一台机器的测量目录。每个场景只选定一轮，窗口全部跳过时只传离屏目录。最后一条使用按[双版本命令](../tasks/todo.md#双版本链接复核)分别构建并在 Windows 同机采集的两套 SDK 数据。

```sh
git rev-parse --verify HEAD
git rev-parse --verify 'v25.11^{commit}'
python3 -B tests/performance/test_summary.py
python3 -B tests/performance/summary.py build/perf-offscreen/performance/Release build/perf-window/performance/Release
python -B tests/performance/summary.py build/candidate/performance/Release --baseline build/v25.11/performance/Release
```

结果与所选原始文件独立归档，说明见[性能专项](../tests/tests/README.md#第六阶段记录约定)。自测沿用[现有 unittest 风格](../tests/common/test_check_ctest.py)，四空格、函数名用小写加下划线，失败指出场景名。

```python
with self.assertRaisesRegex(ValueError, name):
    check_required(suite)
```

## 测试策略与验收标准

1. 按机器、系统、架构、后端、编译器与选项、基准程序版本、输入、采样和显示环境配对，明确区分被测库版本。Windows 两版使用同一套基准源码，分别配套各自的公开头文件和库。交叉链接、历史缩小源图数据或不同工具链的运行均不能组成同机比较。
2. 各批调用总 ns 除以 20 得单次均值，报告 7 个批均值的中位数和最小至最大范围。按批时长计算提交速率，同样报告中位数和范围。显示帧率保留观测区间及证据，峰值内存按场景列字节。对有效的正基线值，相对变化为 `(候选值 / 基线值 - 1) × 100%`，标明耗时、内存增大和帧率下降各自的含义。
3. 用已知数据验证中位数、区间、变化方向和同值零变化。错配、重复、缺批、非有限或非法数值须报错。缺场景或缺显示证据时列出缺口，保留可用摘要，不能给出完整验收通过结论。
4. 完整归档含同一候选版本三平台各 6 份场景记录、Windows 旧版 6 份对照，共 24 份。两版耗时波动区间不重叠或其他指标出现可疑差异时，同机复测并记录原因与结论。原生首版只建立基线，后续在相同条件下复核。

## 边界

- 始终保留原始数据和复测依据，稳定复现的回退记录到本机缺陷清单。
- 设置阻断阈值、改变比较条件或公开上传数据前先确认。
- 禁止修改库实现、跨机器合并排名、覆盖原始数据或以测量缺失推定无回退。

## 延后与待决

P1 图元、文字和解码在各自输入确定后扩展。现有规划未给出严重回退的百分比阈值，V1 用同机复测和人工复核，不据此自动阻断 CI。
