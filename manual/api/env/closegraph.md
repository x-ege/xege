# closegraph

隐藏当前图形窗口。当前实现会保留已初始化的绘图环境。再次调用 [initgraph](initgraph.md) 可能复用该窗口。

## 函数签名

```cpp
void closegraph();
```

## 参数

无。

## 返回值

无。

## 示例代码

```cpp
#include <graphics.h>
int main()
{
    initgraph(640, 480);
    circle(200, 200, 100);
    getch();
    cleardevice();
    getch();
    closegraph();
    return 0;
}
```
