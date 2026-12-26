# 窗口刷新基准规格 V1

[能力地图](capability-map.md) · `window-benchmark` · 已批准

## 目标与技术栈

让维护者在 Windows GDI、macOS Core Graphics、Linux Cairo 的真实桌面测量刷新调用耗时、提交速率、可观测的显示帧率和峰值内存。使用 C++17、CMake/CTest 3.13+、Release 和 `graphics.h`。按客户区绘图像素定义分辨率，另记实际显示尺寸与缩放。

## 命令、目录与风格

以下从仓库根目录在真实桌面运行。`EGE_ENABLE_PERFORMANCE_TESTS` 默认关闭，窗口沿用现有独立开关。

```sh
cmake -S . -B build/perf-window -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_CXX_EXTENSIONS=OFF \
  -DEGE_ENABLE_CPP17=ON -DEGE_BUILD_TEST=ON -DEGE_BUILD_DEMO=OFF -DEGE_BUILD_TEMP=OFF \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_ENABLE_PERFORMANCE_TESTS=ON -DEGE_ENABLE_WINDOW_TESTS=ON
cmake --build build/perf-window --config Release --target ege_window_benchmark
cmake -E chdir build/perf-window ctest -C Release -L '^window$' \
  -R '^performance\.window\.(1080p|4k)$' -j 1 --timeout 120 --output-on-failure -V
```

[窗口程序](../tests/performance/window_benchmark.cpp)与 [CTest 注册](../tests/performance/CMakeLists.txt)位于 `tests/performance/`。沿用四空格、函数左花括号换行和[窗口契约测试](../tests/native/ege_window_resize_contract.cpp)的公开刷新入口。

```cpp
ege::flushwindow();
```

## 测试策略与验收标准

1. 仅在测试、性能、窗口三项开关都开启时注册 `performance.window.1080p` 与 `performance.window.4k`，标签为 `performance;window`。各场景独立进程、串行运行。核对窗口可见、客户区分别为 1920×1080 和 3840×2160，记录显示器刷新率、缩放及同步方式，零项不能通过。
2. 用 `INIT_ANIMATION` 手动刷新，固定整帧背景图案，仅改变可识别的帧序号。预热 5 帧，实测 7 批，每批 20 帧。逐帧记录 `flushwindow()` 进入到返回的 ns，图像生成、更新标记、事件处理与写盘均在调用计时外。每批从首次提交前到末次返回的实际时长另计，包含帧间开销。提交速率为 20 除以该批实际秒数。
3. [刷新返回](../src/window.cpp#L167)只表明调用结束。[Linux 后端](../src/backend/linux/LinuxWindow.cpp#L356)会调用 `XFlush`。实测显示帧率须有可对应帧序号与时间区间的呈现记录，附观测工具、采样时长和去重后显示帧数。缺证据时显示帧率标为待测，禁止以提交速率或显示器标称刷新率代填。
4. 每平台两份[场景记录](../tests/tests/README.md#第六阶段记录约定)各含 140 帧有效提交计时和进程峰值内存。缺少显示证据时仅能确认提交测量。无真实桌面、尺寸不足时记录未测。中途关闭、计时异常或 120 秒超时判失败。正常和可控错误路径均释放图像并关闭窗口，未完成的记录不得用于比较。

## 边界

- 始终记录显示环境，检查窗口存活，复现缺陷记入本机清单。
- 引入采集依赖、改变同步方式或接入日常 CI 前先确认。
- 禁止修改库实现、用隐藏窗口或 Xvfb 代替实机、借限速休眠推算帧率。

## 延后与待决

窗口缩放过程和多显示器迁移另行验收，避免改变固定负载。实机与呈现观测工具按各平台可用条件记录，缺少设备的分辨率保持待验。
