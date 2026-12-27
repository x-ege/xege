# 音乐接口

[对应任务](../../CHECKLIST.md#音乐接口) · [总规划](../../PLAN.md)

26.12 用 `integration.music` 验证 `MUSIC` 的独立链接、缺失文件错误状态和对象销毁。已有 macOS 文件契约继续验证静音 WAV 与损坏文件。音视频处理与真实播放效果不在这组自动测试内。

## 实现方案

1. [独立程序](music_test.cpp)通过公共断言包含 `graphics.h`，使用 C++17，实际调用 `OpenFile`、`IsOpen`、`GetPlayStatus`、`Play` 和 `Close`。链接时使用 XEGE 目标或候选 SDK，不补写后端符号，也不依赖私有头文件。Release 下断言仍有效。
2. 每次构造前，对当前目录下的 `music-not-present.wav` 调用 `stat`，只接受 `ENOENT`。若文件已存在或路径检查失败，测试失败并在构造和打开前返回，不删除或读取文件内容。运行目录必须按配置、测试名隔离，且没有其他进程写入这个文件名。
3. 核对新对象和打开失败后的未打开状态。仅在 `OpenFile` 返回非零、`IsOpen()` 为零且 `GetPlayStatus()` 为未打开时调用 `Play`，再检查状态。随后显式关闭并检查状态。首次对象离开函数作用域、析构完成后，再次构造并重复同一流程。不调用 `initgraph`，不创建音乐样本，不尝试打开成功后的播放。
4. 保留 [macOS 文件契约](../../native/ege_music_contract_test.cpp)的静音 WAV、损坏 MIDI 和宽字符路径验收。它与仅检查缺失文件的 `integration.music` 分开。Linux 成功解码按实际可用后端单列。

默认运行 `integration.music` 的平台为 macOS 和 Linux。Windows 只编译、链接同一源码。Windows 的构造函数加载 `winmm.dll`，`OpenFile` 没有文件存在性前置检查，会直接执行 `MCI_OPEN` 并在失败时重试。这段 `MUSIC` 调用链没有显式创窗或弹框调用，但会进入系统驱动，当前未验证其设备、窗口和弹框行为，因此不将 Windows 运行纳入默认离屏测试。

## 验收标准

| 步骤 | 应观察到的结果 |
| --- | --- |
| Linux 独立链接 | 可执行文件生成，无未解析后端符号。静态库自身编译成功不能覆盖这个检查 |
| 缺失文件前置检查 | 隔离目录内 `music-not-present.wav` 确定不存在。检查不能确认时测试失败，不进入 `MUSIC` 调用 |
| 新对象与打开失败 | 新对象未打开。缺失文件返回非零错误，`IsOpen()` 为假，`GetPlayStatus()` 为 `MUSIC_MODE_NOT_OPEN` |
| 未打开时播放 | `Play()` 返回 `MUSIC_ERROR`，对象仍未打开，关闭和析构后进程正常退出 |
| 关闭与再次构造 | `Close()` 返回零且恢复未打开状态。前一个对象析构后，新对象重复全部缺失文件检查并正常退出 |
| macOS 静音样本 | 现有 100 毫秒样本读出 90 至 110 毫秒，定位到 50 毫秒成功，超出时长失败，关闭后可以再次打开 |

按名运行 `ctest --test-dir <构建目录> -R '^integration\.music$' --output-on-failure`，按模块使用 `-L '^music$'`。现有 `native.ege_music_contract` 仅在 macOS 注册。链接失败时核对 [后端创建点](../../../src/music.cpp#L346)、[工厂声明](../../../src/music_backend/music_backend.h)和[目标源文件](../../../cmake/EgeSources.cmake)，保留完整链接命令与缺失符号。运行失败则记录调用顺序、返回值与状态。Windows、macOS 的真实播放按发版清单单独验收。

[测试注册](CMakeLists.txt)将程序与工作目录放在 `tests/integration/music/run/<配置>/`。Linux 的 `integration.music` 在 CTest 中串行构建独立目标，链接成功后再运行。链接或运行失败都返回非零，普通构建仍能生成其他测试。单独查看 Linux 链接命令可用 `cmake --build <构建目录> --target ege_integration_music --verbose`。Windows 默认构建此目标，不注册运行。

## 本地验证与边界

- macOS arm64、AppleClang 17、Release，`integration.music` 和 `native.ege_music_contract` 均通过。独立调用程序使用 C++11。链接 [#403 候选版](../../cmake/README.md#第四批实包记录) 时，arm64 和 Rosetta x86_64 也都通过。Windows x64 的 MinGW-w64 GCC 16.2 交叉链接通过。
- 2026-12-27，Windows 手动运行同一份缺失文件用例。`fix/26.12-verified-defects` 和 #403 SDK 通过。25.11 在打开失败后调用 `Play()` 得到 0，预期为 `MUSIC_ERROR`。另用 100 毫秒静音 WAV 在修复分支复核中文文件名、时长和重复打开关闭。未测试扬声器输出。详见[独立 SDK](../../WINDOWS.md#独立-sdk)。
- 在临时源码中把 `Play()` 的期望改为成功，两个对象均报告实际为 `MUSIC_ERROR`，退出码为 1，证明失败路径中的播放断言会执行。原始源码保持正确期望并通过。
- 在另一个隔离目录预置同名非音乐哨兵，两个场景均在前置检查失败，退出码为 1。源码在该分支上不构造 `MUSIC`、不调用 `OpenFile`，保留已有文件。
- Debian 12 x86_64 虚拟机、GCC 12.2，源码库和 [#403 候选包](../../cmake/README.md#第四批实包记录) 的 `lib/linux/x86_64/libgraphics.a` 都能链接普通像素程序。用同一份音乐调用源码分别链接，两者都报告 `undefined reference to ege::detail::CreateMiniaudioMusicBackend()`，普通构建成功，按名运行和整套执行均由 `integration.music` 单项报告链接失败，尚未执行 Linux 的状态断言。真实播放与长期资源占用未验收。
