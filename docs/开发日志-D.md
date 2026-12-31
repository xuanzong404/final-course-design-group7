# 吴宣恩开发日志
负责模块：主程序菜单、输入校验、库存预警、导出补货清单、联调测试与编码修复

## 2026-12-27 M1/M2 预警模块设计与初步实现
README 初稿和小组分工，确认自己负责主程序菜单、库存预警、导出补货清单以及最终联调。预警模块与主链表相互独立，因此采用临时单链表 'AlertNode' 实现，结点包含 'Item data'、'int need' 和 'AlertNode* next'。

预警逻辑为遍历主链表，当 'stock < warningValue' 时生成临时结点，补货量 'need = warningValue - stock'。库存等于预警值时不算预警；库存为 0 时补货量等于预警值。'collectAndSort' 按补货量 'need' 从大到小插入临时链表，优先显示缺口更大的物品。'showLowStockAlerts' 输出编号、名称、库存、预警值、建议补货量；没有预警时输出“当前没有库存预警物品”。

编写 'exportLowStockAlerts' 导出补货清单时，在文件开头写入 UTF-8 BOM，保证中文在 Excel 中打开不乱码。显示或导出结束后调用 'destroyAlerts' 逐个释放临时结点，释放前先保存 'next'，不修改主链表的 'next' 和 'size'。

同时编写 'tests/alert_test.cpp'，测试空表、无预警、有预警、库存等于预警值、库存为 0、补货量排序和导出文件。访问结点字段时统一写成 'cur->data.stock'、'cur->data.warningValue' 等形式，避免写成 'cur.stock'。

## 2026-12-28 M2 预警模块编码整理与初始提交

整理 'src/alert.h'、'src/alert.cpp'、'tests/alert_test.cpp' 和初始 'docs/开发日志-D.md'，确认 '.gitignore' 忽略 '*.exe'、'*.o' 和测试导出的 'tests/alert_export_test.csv'，避免把编译产物和测试 CSV 提交到仓库。

检查预警模块接口与函数声明一致：'showLowStockAlerts(const ItemList& list)' 和 'exportLowStockAlerts(const ItemList& list, const std::string& filePath)'。本地完成预警模块和测试的初始代码并推送，后续在 12 月 29 日联调时再统一处理编码问题。

## 2026-12-29 M2/M3 主程序菜单、模块接入与编码修复

拉取远程更新后，确认已有 'M1' 标签以及 'list.cpp'、'features.cpp/h'、'file.cpp/h'、'item.h'、'data/items_sample.csv'。创建并完善 'src/main.cpp' 菜单框架：'main()' 开头定义 'ItemList list;' 并调用 'initList(list)'，循环打印菜单，退出时调用 'destroyList(list)'。菜单输入统一用 'getline' 读取整行，再用 'stoi' / 'stod' 解析并检查 'pos == s.size()'、捕获异常，避免 'cin >> int' 遇到字母时死循环。菜单输入 'abc'、'99' 时提示“无效选择，请输入 0-13 的数字。”并重新显示菜单。增加和修改物品时编写 'readItemFields(bool isModify, const string& fixedId)'，编号用 'isValidId' 校验，类别用 'isValidCategory' 限制为图书、文具、数码、生活用品、运动器材和其他。提交 '43e3a68 feat: 创建主程序菜单框架与输入校验'。

接入文件模块和查询排序统计模块时，编译报 'loadItemsFromFile'、'saveItemsToFile' 未声明，检查发现 'main.cpp' 顶部漏了 '#include "file.h"'，补上后编译通过。随后菜单接入加载、保存、按编号查询、价格升降序和统计，提交 '8689064 feat: 菜单接入文件加载保存、编号查询、价格排序与统计'。联调时遇到中文乱码：Code::Blocks 右下角为 'WINDOWS-936'，保存后把 'main.cpp' 存成 GBK，与 UTF-8 的 'features.cpp' 混用导致统计输出乱码。将 'main.cpp' 转为 UTF-8，并在 'main()' 开头加入 'SetConsoleOutputCP(CP_UTF8);' 和 'SetConsoleCP(CP_UTF8);'，同时引入 '<windows.h>'，菜单和统计中文恢复正常。提交 'fe38300 fix: 主程序设置控制台 UTF-8 输出与输入'。

测试库存预警时发现预警数据正常但表头乱码，检查 'alert.cpp' 和 'alert_test.cpp' 原中文为 GBK，转成 UTF-8 后表头“编号、名称、库存、预警值、建议补货量”正常。提交 'be5c28f fix: 将预警模块及测试转换为 UTF-8'。调试中还遇到 PowerShell 中 .NET 的 'IO.File' 默认工作目录在 'C:\Windows\system32'，直接写相对路径 'src\main.cpp' 报找不到文件，改用 'Resolve-Path' 取得绝对路径后解决。

## 2026-12-29 M3 完整联调测试与文档编写

按“加载 → 显示 → 增加 → 查询 → 修改 → 排序 → 统计 → 预警 → 导出 → 删除 → 保存 → 重启加载”完成联调：加载 'data/items_sample.csv' 显示 12 条；增加 A001 台灯；按编号查 A001 成功、查 Z999 提示未找到；按名称查“台灯”查到 D002；按类别查“生活用品”查到 D001、D002；修改 D002 为护眼台灯、价格 40、库存 5；删除 Z999 失败、删除 A002 成功；价格升序 9.9 到 89、降序 89 到 9.9；统计总数 12、库存总量 42、总价值 1205.3、平均价格 32.1167、六个类别各 2 件；空表统计全为 0；预警显示 B001、E002、A002、C002 及补货量；导出 `tests/low_stock_export.csv`；保存 `data/items_saved_test.csv` 后重启加载，修改和删除结果保持一致。测试生成的临时 CSV 已删除，不提交仓库。

当晚在本地整理 'docs/测试记录-D.md'、'docs/开发日志-D.md'、'docs/报告-D.md' 和 'docs/AI使用说明-D.md'，记录 21 项测试结果及真实调试问题。

## 2026-12-30 M3 文档提交与最终核对

提交 'af2f35d test: 补充主程序与预警联调测试记录'。推送时遇到远程有新提交导致 'rejected'，执行 'git pull --rebase origin main' 后再推送，不使用强推。随后提交 'df0722f docs: 补充 D 开发日志、报告章节与 AI 使用说明'。
