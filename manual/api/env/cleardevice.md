# cleardevice

清除窗口(图像)内容（用当前设置的背景色填充整个图像）。

## 函数签名

```cpp
void cleardevice(
    PIMAGE pimg = NULL
);
```

## 参数

- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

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
