# getcodepage

获取当前 EGE 所使用的代码页。

## 函数签名

```cpp
unsigned int getcodepage();
```

## 参数

无。

## 返回值

代码页，与 Windows 代码页编号一致。EGE 为常用的几个代码页定义了名称。

| 代码页 | 值 | 对应编码 |
| --- | --- | --- |
| EGE_CODEPAGE_ANSI | 0 | ANSI |
| EGE_CODEPAGE_GB2312 | 936 | GB2312 |
| EGE_CODEPAGE_UTF8 | 65001 | UTF-8 |
