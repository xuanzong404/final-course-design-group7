徐欣兰 开发日志
> 负责模块：单链表的定义与基础操作  
> 记录原则：只写实际做过的工作；尚未完成的测试不写成已经通过。
2026-12-24　M1 设计：确定数据结构和接口
阅读课程设计要求，参与确定“校园闲置物品管理系统”场景。核心数据必须自己用单链表组织，不能直接使用 STL 链表容器。
将物品记录定义为 `Item`，字段与样例 CSV 的 9 列一一对应；将链表结点定义为 `ItemNode`，其中 `data` 保存一条物品信息，`next` 保存下一个结点的地址。
将整条链表定义为 `ItemList`，保存 `head` 和 `size`。选择使用不带头结点的单链表，`head == nullptr` 表示空表。
对只读操作使用 `const ItemList&`，对需要修改头指针或长度的操作使用 `ItemList&`。接口中约定：查找成功返回结点地址，找不到返回 `nullptr`；插入、删除、修改用 `bool` 返回成功或失败。
完成 `docs/数据结构与接口设计.md` 并提交，提交号 `a03d487`。
设计时重点考虑了删除头结点、删除尾结点、删除唯一结点、重复编号和空表等边界情况。
2026-12-25　搭建文件并完成基础链表操作
在 `src/item.h` 中写入三个结构体和九个函数声明，在 `src/list.cpp` 中开始实现。
完成了 `initList`、`isEmpty`、`getSize`、`findById`。
设计选择：
`initList` 将 `head` 设为 `nullptr`、`size` 设为 0，保证新链表处于确定的空表状态。
`isEmpty` 直接判断 `head` 是否为空。
`findById` 用 `cur` 从表头依次沿 `next` 查找，返回结点地址或 `nullptr`，不修改链表。
一开始对“函数的返回类型 `bool`”和“函数参数”分不清；后来明确 `bool` 表示函数返回 true 或 false，而 `list` 和 `item` 才是输入参数。
记录一次编码和工具问题：新建 `.gitignore` 后因本地未跟踪文件与远端同名，拉取时被阻止；先把个人规则备份移出，再恢复团队统一版本。个人临时文件规则改放到 `.git/info/exclude`，不提交到公共仓库。
2026-12-25　实现尾插法与遍历输出
`insertTail`
目标：在链表末尾增加新物品，编号重复时拒绝插入。
设计选择：先调用 `findById` 检查重复，再创建新结点。
空表时让 `list.head` 直接指向新结点；
非空表时用 `last` 从 `list.head` 出发，走到 `last->next == nullptr` 的尾结点，再令 `last->next` 指向新结点；
成功后 `list.size++` 并返回 `true`，重复时返回 `false`。
最初参考了 AI 给出的实现思路；意识到课程要求核心代码自己写之后，删除函数体并按步骤重新输入和理解，重点弄清空表分支、尾指针移动和 `->` 与 `.` 的区别。
`printList`
目标：从表头遍历到表尾，输出每条记录的编号、名称、价格和库存。
设计选择：只在 `list.cpp` 中使用 `using namespace std;`，头文件仍写完整的 `std::string`，避免把整个命名空间引入所有包含头文件的源文件。
空表时输出提示后直接 `return`。非空时每轮输出当前结点，并执行 `cur = cur->next`。
发现并修正的文案问题：第一次写成了“暂无数据记录”，与设计文档约定的“暂无物品记录”不一致；检查后改成与文档一致。
2026-12-25　实现按编号删除
实现 `deleteById`，使用 `cur` 指向待检查结点，`prev` 记录 `cur` 的前一个结点。
循环条件为 `cur != nullptr && cur->data.id != id`，每次让 `prev = cur`、`cur = cur->next`。
若 `cur == nullptr` 说明没找到，返回 `false`，链表不变。
若找到：
`prev == nullptr` 表示删除的是第一个结点，令 `list.head = cur->next`；
否则令 `prev->next = cur->next`，可同时处理中间结点和尾结点；
先重新接好链表，再 `delete cur`，然后 `list.size--`，返回 `true`。
这一设计避免了分别写“删除中间结点”和“删除尾结点”两套重复代码。
2026-12-26　实现修改与销毁
`modifyById`
设计约定：不允许修改物品编号，修改后的 `updated.id` 必须与传入的 `id` 相同；通过 `findById` 找到已有结点后，用 `target->data = updated` 整体替换数据，不改变 `next`。
实际遇到的问题：最初把检查条件写成了 `if (id != list.id)`。CLion 将 `list.id` 标黄，因为 `ItemList` 只有 `head` 和 `size`，没有 `id`。第一次只把左边改成 `updated.id`，右边仍是 `list.id`，问题还在；第二次才改正确：
```cpp
  if (updated.id != id) return false;
  ```
原因：把 `updated`（`Item`）和 `list`（`ItemList`）的成员混了。修改后由 `findById` 返回 `nullptr` 判断不存在，再做整条记录赋值。
`destroyList`
目标：释放整条链表的所有 `new` 出来的结点，并把链表恢复为空表。
设计选择：循环中用临时指针 `next` 先保存 `cur->next`，再 `delete cur`，然后 `cur = next`。
原因：结点释放后不能再访问它的 `next`，所以必须“先保存、再释放、再前进”。
循环结束后执行 `list.head = nullptr; list.size = 0;`，使链表可以安全地重新使用。
2026-12-28　Git 同步与阶段标签
发现本地 `main` 比 `origin/main` 多一个提交，但该提交实际只改了 `.gitignore`，没有源代码；通过 `git diff --stat origin/main..HEAD` 确认后，使用 `git reset --mixed origin/main` 丢弃了这个多余的本地提交，未改动任何源码。
确认 `destroyList` 已在远端 `src/list.cpp` 中。
补建设计阶段标签 `M1`，指向提交 `2de8175`，并成功推送到 GitHub。

## 2026-12-29　单链表自动化测试

- 编写并运行 `tests/list_test.cpp`，直接调用自己实现的九个链表函数进行检查。
- 测试覆盖空表、尾插、重复编号、按编号查找、修改、删除头结点/中间结点/尾结点/唯一结点、销毁及重复销毁等情况。
- 实际运行结果：通过 51 项，失败 0 项，退出代码 0。
- 根据实测结果填写 `docs/测试用例表.md`，所有 20 组用例均通过。
- 
尚未完成、后续继续补充




[ ] 补充集成测试中发现的真实问题和修复过程。

[ ] 在最终报告中整理数据结构、函数说明、关键算法和测试截图。