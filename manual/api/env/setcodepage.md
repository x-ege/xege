# setcodepage

设置 MBCS（多字节字符集）字符串所使用的代码页。默认使用的代码页为 ANSI。

## 函数签名

```cpp
void setcodepage(unsigned int codepage);
```

## 参数

- `codepage` 代码页，与 Windows 代码页编号一致。EGE 为常用的几个代码页定义了名称。

| 代码页 | 值 | 对应编码 |
| --- | --- | --- |
| EGE_CODEPAGE_ANSI | 0 | ANSI |
| EGE_CODEPAGE_GB2312 | 936 | GB2312 |
| EGE_CODEPAGE_UTF8 | 65001 | UTF-8 |

## 返回值

无。
