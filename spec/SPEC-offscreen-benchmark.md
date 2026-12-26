# 离屏性能基准规格 V1

[能力地图](capability-map.md) · `offscreen-benchmark` · 已批准

## 目标与技术栈

让维护者在 Windows GDI、macOS Core Graphics、Linux Cairo 上复测等尺寸整图复制和 Alpha 混合，区分调用耗时与进程峰值内存。使用 C++17、CMake/CTest 3.13+、Release 和 `graphics.h` 公开接口。全程无需窗口、显示服务或摄像头。

## 命令、目录与风格

以下从仓库根目录执行。`EGE_ENABLE_PERFORMANCE_TESTS` 默认关闭，关闭时保留原有 Windows 测试。

```sh
cmake -S . -B build/perf-offscreen -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_STANDARD_REQUIRED=ON -DCMAKE_CXX_EXTENSIONS=OFF \
  -DEGE_ENABLE_CPP17=ON -DEGE_BUILD_TEST=ON -DEGE_BUILD_DEMO=OFF -DEGE_BUILD_TEMP=OFF \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_ENABLE_PERFORMANCE_TESTS=ON -DEGE_ENABLE_WINDOW_TESTS=OFF
cmake --build build/perf-offscreen --config Release --target ege_offscreen_benchmark
cmake -E chdir build/perf-offscreen ctest -C Release -L '^offscreen$' \
  -R '^performance\.(copy|alpha)\.(1080p|4k)$' -j 1 --timeout 120 --output-on-failure -V
```

[离屏程序](../tests/performance/offscreen_benchmark.cpp)复用[公共图像对象与断言](../tests/common/test_support.h)，四个场景统一在 [CMake](../tests/performance/CMakeLists.txt) 注册。沿用四空格、局部变量小驼峰和 [`api.putimage` 的显式目标调用](../tests/unit/putimage/putimage_test.cpp)。

```cpp
ege::putimage(target.value, sample.x, sample.y, source.value, SRCCOPY);
```

## 测试策略与验收标准

1. 按 `performance;offscreen` 注册 `performance.copy.1080p`、`performance.copy.4k`、`performance.alpha.1080p`、`performance.alpha.4k`。关闭测试总开关或性能开关时均不注册这四项。核对枚举和实际完成数，零项不能通过。
2. 每场景独立进程，源图和目标图预先分配为 1920×1080 或 3840×2160。复制用 `SRCCOPY`，平铺[贴图测试](../tests/unit/putimage/README.md)的 4×3 样本，逐点精确核对。混合用 `putimage_alphablend`，`COLORTYPE_ARGB32` 源像素 `0x80ff0000`、不透明蓝底、整体因子 128，单次无缩放结果 RGB 为 (64, 0, 191)。两项都核对源图未变。
3. 正确性检查通过后预热 5 次，实测 7 批，每批 20 次。每次先恢复同一底色，只累计从公开调用开始到返回的时间。分配、填图、像素检查和写盘均在计时外。记录每批总 ns、次数和进程峰值字节数，遵守[记录约定](../tests/tests/README.md#第六阶段记录约定)。
4. 每平台须有四份有效结果。分配失败、接口报错、像素不符或测量无效时，输出场景与原因并返回非零。既有旋转失败单独保留，不能据此给复制或混合下结论。

## 边界

- 始终用相同输入和计时边界，Release 仍执行检查，复现缺陷只记入本机清单。
- 改变样本、测量参数或引入额外依赖前先确认。
- 禁止修改库实现、调用私有后端、复用隐藏窗口计时或把性能结果加入正确性门禁。

## 延后与待决

图元、文字、解码按 P1 单独设计样本。跨版本比较由[性能基线](SPEC-performance-baseline.md)负责。
