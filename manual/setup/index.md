# 安装与配置

使用 C++ 编译器和 `.cpp` 后缀。先确认操作系统、编译器、架构和构建类型与库文件匹配。历史发行包可能缺少当前源码支持的原生后端。

## 使用预编译 SDK

从 [EGE 官网](https://xege.org/install_and_config) 或 [GitHub Releases](https://github.com/x-ege/xege/releases) 下载并解压 SDK，保留 `include`、`lib` 和 `demo` 的目录结构。

- **Visual Studio**　在项目属性中把 SDK 的 `include` 加到 C/C++ 附加包含目录，把匹配的库目录加到链接器附加库目录。头文件按 `_DEBUG` 自动选择 `graphicsd.lib` 或 `graphics.lib`。
- **MinGW**　使用与 `libgraphics.a` 匹配的 g++。把下方的路径替换为实际路径，库选项放在源码之后。
- **macOS**　选择含 `lib/macOS/libgraphics.a` 的 SDK，使用 AppleClang 和包内的 CMake 配置链接系统框架。
- **Linux**　先检查包内是否含原生 Linux 库。MinGW 生成的 Windows 库不能直接链接到 Linux 程序。缺少原生库时按下节从源码构建。

```sh
g++ main.cpp -I"path/to/include" -L"path/to/lib/mingw64" -lgraphics -lgdiplus -lgdi32 -limm32 -lmsimg32 -lole32 -loleaut32 -lwinmm -luuid -o main.exe
```

如果 SDK 根目录附带 `CMakeLists.txt`，可以在该目录执行以下命令验证示例。

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target graph_5star
```

## 从源码构建

从 [源码仓库](https://github.com/x-ege/xege) 获取源码。下列命令只构建绘图示例，关闭摄像头采集。需要摄像头时还要初始化 `ccap` 子模块。

### macOS

安装 Xcode Command Line Tools，在仓库根目录执行以下命令。原生后端使用 Core Graphics 和 AppKit，部署目标为 macOS 11.0 或以上。

```sh
cmake -S . -B build/mac -DEGE_DEFAULT_BACKEND=COREGRAPHICS -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_BUILD_DEMO=ON
cmake --build build/mac --target graph_5star
./build/mac/demo/graph_5star
```

### Linux

以下命令适用于 Debian / Ubuntu。运行窗口示例需要可用的 X11 显示环境。

```sh
sudo apt-get install build-essential cmake pkg-config libcairo2-dev libx11-dev
cmake -S . -B build/linux -DEGE_DEFAULT_BACKEND=CAIRO -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_BUILD_DEMO=ON
cmake --build build/linux --target graph_5star
./build/linux/demo/graph_5star
```

### Windows

安装 Visual Studio 的「使用 C++ 的桌面开发」工作负载和 CMake，在开发人员终端中执行以下命令。

```sh
cmake -S . -B build/win -DEGE_ENABLE_CAMERA_CAPTURE=OFF -DEGE_BUILD_DEMO=ON
cmake --build build/win --config Release --target graph_5star
```

更多选项见仓库根目录的 `BUILD.md`。

## 验证配置

运行[快速开始](../intro/index.md)里的程序。找不到 `graphics.h` 时，检查包含目录是否同时包含 `ege.h` 和 `ege` 子目录。链接器报未定义符号时，检查库文件架构、链接顺序和编译器版本。
