# ege_path 类

:::{container} illustrated

一条路径可以包含直线、曲线、闭合形状和文字轮廓。添加图形只改变路径数据。

![左侧只沿闭合路径描边，右侧用相同路径填充内部。](vector-path.svg)

保存好路径后，可以多次调用 [ege_drawpath](ege_drawpath.md) 或 [ege_fillpath](ege_fillpath.md)，复用相同的几何轮廓。

:::

## 类型定义

```cpp
struct ege_path
{
private:
    void* m_data;

public:
    ege_path();
    ege_path(const ege_point* points,  const unsigned char* types, int count);
    ege_path(const ege_path& path);
    virtual ~ege_path();

    const void* data() const;
    void* data();
    ege_path& operator=(const ege_path& path);
};
```
