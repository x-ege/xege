# 预定义常量

其他预定义常量列表

| 宏 | 说明 | 最低版本要求 |
| --- | --- | --- |
| EGE_FOR_AUTO_CODE_COMPLETETION_ONLY | 当该常量被定义时,表示当前是 IDE 为了智能提示功能，正在解析 ege.h 文件获取相关定义。 在这种情况下 <ege.h> 将不会包含 <windows.h>，以尽量减少出现在智能提示列表中的 Windows API 定义数量。 | 24.04 |
| EGE_VERSION | EGE 版本(字符串，格式为 "YY.0M.Patch"(年份.月份.修订)，当 Patch 为 0 时使用 "YY.0M"。 （取年份后两位，月份不足两位时补 0) | 24.04 |
| EGE_VERSION_MAJOR | EGE 主版本号（取年份后两位） | 24.04 |
| EGE_VERSION_MINOR | EGE 次版本号（月份不足两位时补 0） | 24.04 |
| EGE_VERSION_PATCH | EGE 修订版本号 | 24.04 |
| EGE_VERSION_NUMBER | EGE 版本号(十进制整数类型，等于 10000 * major + 100 * minor + patch) | 24.04 |
| EGE_MAKE_VERSION_NUMBER(major, minor, patch) | 由 major, minor, patch 生成对应的版本号 | 24.04 |
