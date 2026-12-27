# ege_setpattern_texture

:::{container} illustrated

用 [ege_gentexture](ege_gentexture.md) 生成纹理后，选取其中一块矩形区域，作为高级绘图的填充图案。

![左侧是放大后的纹理单元，右侧将它水平重复四次、垂直重复三次。](vector-tile.svg)

若填充区域较大，纹理会按单元重复铺开。纹理使用 ARGB 颜色，透明度为 0 的像素不显示。

:::

## 函数签名

```cpp
void ege_setpattern_texture(
    PIMAGE texture,
    float x,
    float y,
    float w,
    float h,
    PIMAGE pimg= NULL
);
```

## 参数

- `texture` 用作填充的纹理图像，需要先使用ege_gentexture()生成纹理，不可为NULL。
- `x, y, w, h` 纹理图像上作为纹理填充的区域，区域必须在纹理图像范围内，否则填充失效。 (设置好区域后，区域的左上角将与目标图像视口原点对齐，如果想任意调整对齐位置， 可以通过setviewport()设置视口改变原点位置)
- `pimg` 目标图像。`NULL` 使用[当前绘图目标](../env/settarget.md)，默认是窗口的活动绘图页。

## 返回值

无。

## 示例代码

```cpp
#include <graphics.h>
int main()
{
    initgraph(640, 480, 0);

    setbkcolor(WHITE);
    setcolor(EGEACOLOR(0xFF, RED));
    setfillcolor(EGEACOLOR(0xFF, BLUE));

    //创建图像
    PIMAGE pimg = newimage();
    ege_fillellipse(300, 0, 100, 100);
    getimage(pimg, 300, 0, 100, 100);

    //可设置图像透明度
    ege_setalpha(0xFF, pimg);

    //生成纹理图像
    ege_gentexture(true, pimg);

    //设置纹理填充模式
    ege_setpattern_texture(pimg, 0, 0,100, 100);

    //通过设置视口方法设置纹理对齐
    setviewport(50, 50, 700, 700, false);

    //下面有填充的高级函数会使用纹理填充图形
    ege_fillrect(-100, -100, 320, 320);
    ege_fillellipse(200, 200, 300, 300);

    ege_setpattern_none();
    delimage(pimg);
    getch();
    closegraph();

    return 0;
}
```
