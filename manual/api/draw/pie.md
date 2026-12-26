# pie

画饼形线框。
线条颜色由 setcolor() 或 setlinecolor() 指定。

## 函数签名

```cpp
void pie(
    int x,
    int y,
    int stangle,
    int endangle,
    int xRadius,
    int yRadius,
    PIMAGE pimg = NULL
);

void pief(
    float x,
    float y,
    float stangle,
    float endangle,
    float xRadius,
    float yRadius,
    PIMAGE pimg = NULL
);
```

## 参数

- `x` 饼形的圆心 x 坐标。
- `y` 饼形的圆心 y 坐标。
- `stangle` 饼形的起始角的角度。
- `endangle` 饼形的终止角的角度。
- `xRadius` 饼形的水平半径。
- `yRadius` 饼形的垂直半径。
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。
