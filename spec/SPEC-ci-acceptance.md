# CI 验收规格 V1

[能力地图](capability-map.md) · `ci-acceptance` · 已批准

## 目标与技术栈

发版人员能凭同一个完整 Git SHA 复核三平台必测结果，并从托管失败产物定位具体用例。沿用[现有矩阵](../tests/common/README.md#持续集成)与 GitHub Actions。库、测试和 SDK 调用方按 C++17 验收，保留 `EGE_ENABLE_CPP17=ON`。项目兼容 CMake 3.13，生成 JUnit 使用 CTest 3.21+，检查使用 Python 3 标准库。

## 命令、目录与风格

在仓库根目录复查已按[工作流](../.github/workflows/)构建的作业。下例为 macOS，分别记录 CTest 和检查脚本的退出码。检查脚本按执行平台选择名单，Windows 使用 `python`。

```sh
git rev-parse HEAD
ctest --test-dir build/native-coregraphics --output-on-failure --no-tests=error --output-junit xege-tests.xml
python3 -B tests/common/test_check_ctest.py
python3 -B tests/common/check_ctest.py build/native-coregraphics/xege-tests.xml
```

[报告检查](../tests/common/check_ctest.py)与[脚本测试](../tests/common/test_check_ctest.py)留在 `tests/common/`，运行记录关联[测试矩阵](../tests/native/TEST_MATRIX.md)。沿用四空格、蛇形命名和带用例名的诊断。

```python
raise ValueError(f"{name}: unexpected {child.tag} in a passing result")
```

## 测试策略与验收标准

1. 按实际检出的 SHA、作业链接和运行轮次核对平台、架构、工具链、配置及结果。Windows 的 MSVC v142、v143、可用的 v145 和 MSYS2 MinGW 均跑 Debug、Release，保留 `-LE performance`。macOS Core Graphics 跑 Debug、Release。Linux Cairo 跑 Release，保留 Xvfb 和虚拟 V4L2，ccap 单列。工具链未探测到须注明，交叉链接、取消和跳过均不计通过。
2. 每个适用作业的 CTest、检查脚本及其自测均须成功。Windows 20 项、macOS 和 Linux 各 23 项必测均恰有一条 `status="run"`，含 `cmake.source_cxx17`。缺失、重复、禁用、未运行、跳过、失败和错误均须被拒绝，以脚本自测核对。独立 `sdk.consumer` 沿用单独记录。
3. 逐平台从[现有上传入口](../.github/actions/ctest-results/action.yml)实际下载失败作业的 `xege-tests-<作业名>-<配置>`，解包核对 JUnit、`Last*.log` 和该配置已生成的产物，记录可定位的用例及错误。仅有上传日志、产物过期或未产生失败样本时，下载项保留待验。可使用同一上传规则下可追溯的真实失败记录，明确区分其 SHA 与候选版通过证据。

## 边界

- 始终保留真实失败和原始证据，复现的库缺陷记入本机清单。
- 变更工作流、必测名单或人为制造托管失败前先确认。
- 禁止修改库实现、放宽断言、以本机结果替代托管运行或混用提交凑齐矩阵。

## 延后与待决

覆盖率和自动差异图按[总规划](../tests/PLAN.md#后续扩展)留到 P1。候选 SHA、运行链接和可下载的失败样本以实际验收时的记录为准。
