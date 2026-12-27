# 画圆与控制台

## 空心圆

```cpp
#include <graphics.h>

int main()
{
    initgraph(640, 480, INIT_DEFAULT);
    setbkcolor(EGERGB(226, 245, 243));
    cleardevice();
    setlinecolor(EGERGB(13, 121, 105));
    setlinewidth(8);
    circle(200, 200, 100);
    getch();
    closegraph();
    return 0;
}
```

[circle](../api/draw/circle.md) 只绘制轮廓。需要填充时参考 [fillcircle](../api/draw/fillcircle.md) 和 [solidcircle](../api/draw/solidcircle.md)。

## MSVC 控制台

MSVC 下如需在图形窗口之外显示控制台，可在包含头文件前定义 `SHOW_CONSOLE`。

```cpp
#define SHOW_CONSOLE
#include <graphics.h>
```

## 旧版 Visual C++ 工程

维护 VC6 项目时，可参考旧版界面。新项目请参考[安装与配置](../setup/index.md)。

1. 创建 Win32 Console Application 空项目。

![VC6 新建控制台工程](vc6.jpg)

2. 添加 C++ Source File，将示例保存到新建的 `.cpp` 文件中。

![VC6 新建 C++ 源文件](vc62.jpg)
