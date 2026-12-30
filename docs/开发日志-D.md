\# 开发日志-D（吴宣恩）



\## 1. 我负责的内容

主程序菜单、输入校验、预警模块、导出补货清单、联调测试与编码修复。



\## 2. 设计选择

\- 主程序用 getline 读取整行，再用 stoi/stod 和完整位置判断做校验，避免 cin >> 遇到字母死循环。

\- 菜单覆盖：显示、增加、删除、修改、按名称/类别/编号查询、价格排序、统计、预警、导出、加载、保存、退出。

\- 预警模块用临时单链表 AlertNode 收集 stock < warningValue 的物品，按建议补货量降序插入；显示或导出后调用 destroyAlerts 释放，不影响主链表。

\- 退出时调用 destroyList 释放主链表。



\## 3. 真实遇到的问题与修复

1\. main.cpp 漏 #include "file.h"，编译报 loadItemsFromFile、saveItemsToFile 未声明。补 include 后编译通过。

2\. Code::Blocks 右下角是 WINDOWS-936，保存后把 main.cpp 存成 GBK，和 UTF-8 的 features.cpp 混用，统计输出出现乱码。把 main.cpp 转 UTF-8，并在 main() 加 SetConsoleOutputCP(CP\_UTF8); SetConsoleCP(CP\_UTF8); 后恢复正常。

3\. PowerShell 中 .NET 的 IO.File 默认工作目录是 C:\\Windows\\system32，直接写相对路径 src\\main.cpp 会报找不到文件；改用 Resolve-Path 后修复。

4\. alert.cpp、alert\_test.cpp 原中文为 GBK，主程序切 UTF-8 后预警表头乱码；转成 UTF-8 后表头恢复正常。

5\. 错误路径加载、查询不存在编号、删除不存在编号均已测试，能给出明确失败提示且不崩溃。

6\. 保存后重启重新加载，验证修改的 D002 保留、删除的 A002 不恢复。



\## 4. 测试结果

完整测试表见 docs/测试记录-D.md。空表、非法输入、增删改查、排序、统计、预警、导出、保存重载均通过。

