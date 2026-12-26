# 构建与 SDK 兼容性

[对应任务](../CHECKLIST.md#构建与-sdk-兼容性) · [总规划](../PLAN.md)

## 实现方案

先核对[发版计划](../../docs/26.12/26.12%20Release%20Plan.md)和[编译指南](../../BUILD.md)中的支持范围。按平台、架构和编译器记录两项独立结果，并在结果中写明实际生效的语言标准。

| 验证对象 | 做法 | 通过标准 |
| --- | --- | --- |
| 从源码构建库 | 按[顶层选项](../../CMakeLists.txt)分别配置默认值和 `EGE_ENABLE_CPP17=OFF`，旧标准验证关闭摄像头、示例和测试，只构建 `xege` | 约定的编译器与标准能生成静态库，实际编译参数与指定标准一致 |
| 预编译 SDK | 在源码树外解压候选包，使用包内头文件、库及平台系统依赖构建独立程序 | 编译、链接、运行均成功，不引用源码私有头文件、本机其他 XEGE 或测试辅助库 |

复用[英文头文件](../native/public_headers_en.cpp)和[中文头文件](../native/public_headers_zh.cpp)的布局检查，各自单独编译。另用 `graphics.h` 调用 `newimage`、`putpixel`、`getpixel` 和 `delimage`，比较真实像素并返回进程状态。macOS 保留 AppKit 两种包含顺序。`HWND` 等类型可声明与资源功能可用分别记录。

## 子项目隔离

在仓库外创建 CMake 宿主工程，先调用 `enable_testing()`，再用 `add_subdirectory` 引入 XEGE。宿主程序只链接 `xege`，要求严格 C++11，创建 `2×2` 图像并读回写入的像素。用两个独立构建目录比较默认设置和 `-DEGE_BUILD_TEST=ON`。

macOS arm64、AppleClang 17、Release、关闭摄像头时，默认仅注册宿主的一项测试，未生成编解码样本目录。第三批显式开启后新增 7 项公开接口测试、1 项内部编码测试和 14 项原生测试。两种配置下宿主均通过，`__cplusplus` 保持 `201103L`，未定义 `EGE_TEST_ARTIFACT_DIR`。子项目中的 `api.codec` 通过，`api.putimage` 与[独立构建](../README.md#第三批验收记录)相同，旋转有 19 处断言失败。

## Windows x64 交叉构建

使用[仓库工具链](../../cmake/toolchains/mingw-w64.cmake)，在 macOS arm64 上以 MinGW-w64、GCC 16.2.0、Release、关闭摄像头交叉构建 GDI。第三批的 8 个模块程序和 7 个性能程序均已链接。8 个模块程序又单独以 `-std=c++11 -DNDEBUG` 链接默认库，全部生成 x86-64 PE32+ 控制台程序。

宿主机只运行 `ctest -R '^cmake\.'` 的 3 项检查，全部通过。用 `ctest -N -LE performance` 核对公共测试名，在 Windows 上去掉 `-N` 复测。交叉构建结果不计入 Windows 运行通过数。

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
