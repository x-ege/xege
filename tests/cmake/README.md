# 构建与 SDK 兼容性

[对应任务](../CHECKLIST.md#构建与-sdk-兼容性) · [总规划](../PLAN.md)

## 实现方案

先核对[发版计划](../../docs/26.12/26.12%20Release%20Plan.md)和[编译指南](../../BUILD.md)中的支持范围。按平台、架构和编译器记录两项独立结果，并在结果中写明实际生效的语言标准。

| 验证对象 | 做法 | 通过标准 |
| --- | --- | --- |
| 从源码构建库 | 按[顶层选项](../../CMakeLists.txt)分别配置默认值和 `EGE_ENABLE_CPP17=OFF`，旧标准验证关闭摄像头、示例和测试，只构建 `xege` | 约定的编译器与标准能生成静态库，实际编译参数与指定标准一致 |
| 预编译 SDK | 在源码树外解压候选包，使用包内头文件、库及平台系统依赖构建独立程序 | 编译、链接、运行均成功，不引用源码私有头文件、本机其他 XEGE 或测试辅助库 |

复用[英文头文件](../native/public_headers_en.cpp)和[中文头文件](../native/public_headers_zh.cpp)的布局检查，各自单独编译。另用 `graphics.h` 调用 `newimage`、`putpixel`、`getpixel` 和 `delimage`，比较真实像素并返回进程状态。macOS 保留 AppKit 两种包含顺序。`HWND` 等类型可声明与资源功能可用分别记录。

## 复现旧标准问题

在 macOS 仓库根目录使用独立构建目录。C++14 是复现条件，最低支持版本按各工具链分别确认。

```sh
cmake -S . -B build/compat-cxx14 -DCMAKE_BUILD_TYPE=Release \
  -DEGE_BUILD_DEMO=OFF -DEGE_BUILD_TEST=OFF -DEGE_BUILD_TEMP=OFF \
  -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_ENABLE_CPP17=OFF \
  -DCMAKE_CXX_STANDARD=14 -DCMAKE_CXX_STANDARD_REQUIRED=ON \
  -DCMAKE_OBJCXX_STANDARD=14 -DCMAKE_OBJCXX_STANDARD_REQUIRED=ON
cmake --build build/compat-cxx14 --target xege --config Release
```

macOS arm64、AppleClang 17 下，简单的 C++14 调用程序可以链接默认库。上述源码构建在 [thread_queue.h](../../src/thread_queue.h#L17) 的 `std::lock_guard` 模板参数推导处失败。修复后需完整构建，首条报错消失只说明通过了该编译点。

## 验收

在启用 `EGE_BUILD_TEST` 的常规构建目录运行 `ctest -C Release -R '^cmake\.' --output-on-failure`，再执行两条独立验证。Windows 以同一份调用源码分别链接 `v25.11` 和候选 SDK，检查公共子集的返回值与绘制结果。Linux 另跑[音乐链接测试](../integration/music/README.md)。缺少工具链时记录未测，不能用配置探测替代目标平台执行。
