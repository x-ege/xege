# EGE 发布制品说明 / Release Artifacts Documentation

本目录包含用于创建 EGE 发布包的资源文件。

## 文件说明

### CMakeLists.txt

这是发布包根目录的 CMake 配置文件，用于让用户能够直接使用发布包编译示例程序。

**特性：**
- 自动检测编译器类型和版本
- 自动选择对应的静态库目录
- 支持发布包实际携带的 MSVC (VS2019/VS2022) 和 MinGW-w64 编译器
- 支持 macOS AppleClang 原生构建和 Linux MinGW 交叉编译环境
- 包含 demo 目录下所有示例程序的编译配置

**库目录映射：**
- MSVC: 实际 linker 至少 14.29.30133；v142 使用 vs2019/msvc，14.44.35207+ 可选择 vs2022
- MinGW (Windows): 默认使用 `lib/mingw64/`
- MinGW (Ubuntu): 使用 `lib/mingw-w64-debian/`
- AppleClang (macOS): 使用 `lib/macOS/` 原生通用静态库
- Code::Blocks: 使用 `lib/codeblocks/`
- CLion: `lib/clion/`（GCC 13.1）；小熊猫 C++: `lib/redpanda/`（GCC 11.4-r0）

## 发布包结构

下一版本发布包（如 `ege-{version}.7z`）解压后的目录结构如下：

```
ege-{version}/
├── CMakeLists.txt          # 根目录 CMake 配置（来自本目录）
├── README.md / BUILD.md   # 使用与构建指南
├── RELEASE.md / LICENSE  # 变更记录与许可证
├── THIRD_PARTY_NOTICES.md / licenses/ # 组件原始许可证文本
├── source/                # 完整对应源码归档及子模块
├── demo/                   # 示例程序源代码（不含编译配置）
│   ├── *.cpp               # 示例程序
│   ├── *.rc                # 资源文件
│   ├── *.jpg, *.png        # 图片资源
│   ├── macos-camera-info.plist # macOS camera demo 权限说明
│   └── gmp-demo/           # GMP 示例（如果有）
├── doc/                    # 文档
├── include/                # 头文件
│   └── ege/                # EGE 头文件
├── lib/                    # 静态库
│   ├── vs2022/x64/         # Visual Studio 2022 静态库
│   ├── vs2019/x64/         # Visual Studio 2019 静态库
│   ├── mingw64/            # MinGW-w64 (MSYS2) 静态库
│   ├── codeblocks/         # Code::Blocks 25.03 静态库
│   ├── clion/              # WinLibs GCC 13.1 静态库
│   ├── redpanda/           # 小熊猫 C++ GCC 11.4-r0 静态库
│   ├── mingw-w64-debian/   # Ubuntu 交叉编译静态库
│   └── macOS/              # macOS 原生通用静态库 (arm64/x86_64)
├── manual/                 # 静态手册，打开 manual/index.htm
├── man/                    # 旧版手册，保留原入口和路径
├── egelogo.jpg             # EGE Logo
├── version.txt             # 版本号
└── 说明.txt                # README (README.md 的副本)
```

## 使用发布包

用户下载并解压发布包后，可以直接使用 CMake 编译示例程序：

```bash
cd ege-<version>
mkdir build
cd build
cmake ..
cmake --build .
```

或者在 Visual Studio 中直接打开 `CMakeLists.txt`。

## 发布流程

### 正式发布（推荐）

1. 更新 `include/ege.h` 中的版本号（`EGE_VERSION_MAJOR`, `EGE_VERSION_MINOR`, `EGE_VERSION_PATCH`）

2. 推送符合规则的版本标签：
   ```bash
   git tag v25.11      # 格式: v{major}.{minor}[.{patch}][-suffix]
   git push origin v25.11
   ```

3. GitHub Actions 会自动：
   - **验证标签格式和版本号**
   - 在各个平台上编译所有版本的静态库
   - 组织文件到发布包结构
   - 创建 `.7z` 和 `.zip` 压缩包
   - 创建 GitHub Release（草稿模式）

4. 在 GitHub Release 页面检查并发布

**重要提示：**
- 标签版本必须与 `include/ege.h` 中的版本匹配
- 标签必须在 master 分支上
- 标签格式: `/^v([0-9]+)\.([0-9]+)(\.([0-9]+))?(-[a-zA-Z0-9_]+)?$/`

### 测试发布

1. 在 GitHub Actions 页面，选择 "Release Package" 工作流
2. 点击 "Run workflow"
3. 输入测试版本号（如 `25.11-test`）
4. 点击 "Run workflow" 开始

**注意：** 测试发布不会创建 GitHub Release，制品可在 Actions 页面下载。

## 开发说明

### 修改 CMakeLists.txt

如果需要修改发布包的 CMakeLists.txt：

1. 编辑 `.github/release-assets/CMakeLists.txt`
2. 提交更改
3. 下次发布时会自动使用新的配置

### 修改发布流程

发布流程定义在 `.github/workflows/release.yml` 中。主要组成部分：

1. **build-msvc-libraries**: 编译 MSVC 版本静态库
2. **build-mingw-windows-libraries**: 编译 MinGW Windows 版本静态库
3. **build-linux-cross-library**: 在 Linux 上交叉编译 Windows/MinGW 静态库
4. **build-macos-native-library**: 生成 arm64/x86_64 universal macOS 静态库
5. **create-release-package**: 组装发布包并创建压缩包

### 添加新的编译器支持

要添加新的编译器版本支持：

1. 在 `release.yml` 中添加对应的构建任务
2. 在 `CMakeLists.txt` 中添加库路径映射
3. 更新本文档

## 注意事项

1. **库文件命名**: 
   - MSVC: `graphics.lib` (Release), `graphicsd.lib` (Debug)
   - MinGW: `libgraphics.a`

2. **对应源码**: source/ 下源码归档包含固定 core 与 ccap 子模块、构建脚本及原始许可文件；主 SDK 仍为预编译消费目录。

3. **Demo 文件**: 发布包中的 demo 目录不包含 `CMakeLists.txt` 和 `ege_release.cmake`，这些文件仅用于源码编译

4. **版本兼容性**: 
   - 候选包仅有 v142/v143；最小实测 linker 14.29.30133，旧 MSVC 不可直接消费当前库；源码另需现代编译器
   - MinGW 库按实际 GCC/目标/CRT/线程/异常模型区分，CMake 不匹配时拒绝；Windows 可显式设 EGE_MINGW_VARIANT

5. **macOS**:
   - 原生库是 `arm64`/`x86_64` universal archive，最低目标为 macOS 11.0
   - CMake 会链接 AppKit、CoreGraphics、CoreText、ImageIO、Foundation、
     AVFoundation、CoreVideo、CoreMedia、Accelerate、AVFAudio 和 AudioToolbox
   - camera demo 已内嵌 `NSCameraUsageDescription`，首次运行仍会由系统请求摄像头权限

## 相关链接

- [xege-sdk 仓库](https://github.com/x-ege/xege-sdk) - 旧的发布仓库（参考）
- [EGE 官网](https://xege.org)
- [构建指南](../../BUILD.md)
