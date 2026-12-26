# 音乐接口

[对应任务](../../CHECKLIST.md#音乐接口) · [总规划](../../PLAN.md)

26.12 只验证 `MUSIC` 的独立链接和已有文件状态。音视频处理与真实播放效果不在这组自动测试内。

## 实现方案

1. 在 Linux 上编译只包含公开头文件的独立程序，创建 `MUSIC` 并实际调用 `OpenFile`、`IsOpen`、`GetPlayStatus`、`Play` 和 `Close`。链接时使用 XEGE 目标或候选 SDK，禁止在测试中补写后端符号。
2. 在独立输出目录选取确认不存在的文件名。先检查打开结果，仅在确定未打开时调用 `Play`，确保不会触发真实播放。让对象离开作用域后再次构造并复测。
3. 保留 [macOS 文件契约](../../native/ege_music_contract_test.cpp)的静音 WAV 和损坏文件样本。Linux 首先验证失败路径，成功解码按实际可用后端单列。

## 验收标准

| 步骤 | 应观察到的结果 |
| --- | --- |
| Linux 独立链接 | 可执行文件生成，无未解析后端符号。静态库自身编译成功不能覆盖这个检查 |
| 新对象与打开失败 | 新对象未打开。缺失文件返回非零错误，`IsOpen()` 为假，`GetPlayStatus()` 为 `MUSIC_MODE_NOT_OPEN` |
| 未打开时播放 | `Play()` 返回 `MUSIC_ERROR`，对象仍未打开，关闭和析构后进程正常退出 |
| macOS 静音样本 | 现有 100 毫秒样本读出 90 至 110 毫秒，定位到 50 毫秒成功，超出时长失败，关闭后可以再次打开 |

现有 `native.ege_music_contract` 仅在 macOS 注册。新增 Linux 用例按 `music` 筛选。链接失败时核对 [后端创建点](../../../src/music.cpp#L332)、[工厂声明](../../../src/music_backend/music_backend.h)和[目标源文件](../../../cmake/EgeSources.cmake)，保留完整链接命令与缺失符号。运行失败则记录调用顺序、返回值与状态。Windows、macOS 的真实播放按发版清单单独验收。
