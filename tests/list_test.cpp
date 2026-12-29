#include "../src/item.h"

#include <iostream>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

int passed = 0;
int failed = 0;

void check(bool condition, const string& name) {
    if (condition) {
        ++passed;
        cout << "[通过] " << name << '\n';
    } else {
        ++failed;
        cout << "[失败] " << name << '\n';
    }
}

Item makeItem(const string& id, const string& name, double price, int stock) {
    Item item;
    item.id = id;
    item.name = name;
    item.category = "图书";
    item.price = price;
    item.stock = stock;
    item.condition = "九成新";
    item.listedDate = "2026-09-01";
    item.warningValue = 2;
    item.remark = "";
    return item;
}

string capturePrint(const ItemList& list) {
    ostringstream buffer;
    streambuf* old = cout.rdbuf(buffer.rdbuf());
    printList(list);
    cout.rdbuf(old);
    return buffer.str();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    ItemList list;

    // 1. 初始化与空表边界
    initList(list);
    check(list.head == nullptr && list.size == 0, "初始化后 head 为空且 size 为 0");
    check(isEmpty(list), "空表 isEmpty 返回 true");
    check(getSize(list) == 0, "空表 getSize 返回 0");
    check(findById(list, "A001") == nullptr, "空表查找返回 nullptr");
    Item probe = makeItem("A001", "高等数学教材", 25.00, 3);
    check(!deleteById(list, "A001"), "空表删除返回 false");
    check(!modifyById(list, "A001", probe), "空表修改返回 false");
    check(capturePrint(list).find("暂无物品记录") != string::npos, "空表打印提示“暂无物品记录”");

    // 2. 尾插及链表连接关系
    Item a = makeItem("A001", "高等数学教材", 25.00, 3);
    Item b = makeItem("A002", "大学英语四级真题", 18.50, 1);
    Item c = makeItem("A003", "程序设计教材", 32.00, 5);
    check(insertTail(list, a), "空表插入 A001 成功");
    check(list.head != nullptr && list.size == 1, "插入首结点后 head 非空且 size 为 1");
    check(list.head->next == nullptr, "只有一个结点时 next 为 nullptr");
    check(insertTail(list, b) && insertTail(list, c), "继续尾插 A002、A003 成功");
    check(getSize(list) == 3, "尾插三条后 size 为 3");
    check(!isEmpty(list), "非空表 isEmpty 返回 false");
    check(list.head->data.id == "A001" &&
          list.head->next->data.id == "A002" &&
          list.head->next->next->data.id == "A003",
          "尾插保持 A001 -> A002 -> A003 的顺序");
    check(list.head->next->next->next == nullptr, "尾结点 next 为 nullptr");

    // 3. 重复编号
    Item duplicate = makeItem("A002", "重复编号不应插入", 99.00, 9);
    check(!insertTail(list, duplicate), "插入重复编号 A002 返回 false");
    check(list.size == 3, "重复插入失败后 size 仍为 3");
    check(list.head->next->data.name == "大学英语四级真题", "重复插入失败不改变原记录");
    check(list.head->next->next->next == nullptr, "重复插入失败不产生多余结点");

    // 4. 按编号查找
    check(findById(list, "A001") == list.head, "按编号找到头结点");
    check(findById(list, "A002") == list.head->next, "按编号找到中间结点");
    check(findById(list, "A003") == list.head->next->next, "按编号找到尾结点");
    check(findById(list, "A999") == nullptr, "查找不存在的编号返回 nullptr");

    // 5. 打印非空表
    string text = capturePrint(list);
    check(text.find("A001") != string::npos && text.find("A002") != string::npos &&
          text.find("A003") != string::npos, "遍历输出包含全部三条记录及其编号");

    // 6. 修改：编号不可改变、目标不存在、正常修改
    ItemNode* middle = list.head->next;
    Item tailBefore = list.head->next->next->data;
    Item badId = makeItem("A999", "不应写入", 99.00, 9);
    check(!modifyById(list, "A002", badId), "修改时新旧编号不一致返回 false");
    check(middle->data.name == "大学英语四级真题", "编号不一致时原记录不变");
    Item notExist = makeItem("A404", "不存在", 1.00, 1);
    check(!modifyById(list, "A404", notExist), "修改不存在的编号返回 false");
    Item updated = makeItem("A002", "新名称", 30.50, 10);
    updated.remark = "已修改";
    check(modifyById(list, "A002", updated), "修改已存在的 A002 返回 true");
    check(findById(list, "A002") == middle, "修改后结点地址和位置不变");
    check(middle->data.name == "新名称" && middle->data.price == 30.50 &&
          middle->data.stock == 10 && middle->data.remark == "已修改",
          "修改后各字段更新为新数据");
    check(list.size == 3 && list.head->data.id == "A001" &&
          middle->next->data.id == "A003" &&
          middle->next->data.listedDate == tailBefore.listedDate,
          "修改后相邻结点连接、顺序及 size 不变");

    // 7. 删除头结点
    check(deleteById(list, "A001"), "删除头结点 A001 返回 true");
    check(list.head == middle && list.size == 2, "删头后 head 指向原第二个结点，size 为 2");
    check(findById(list, "A001") == nullptr, "删除后按编号查不到 A001");
    check(list.head->next != nullptr && list.head->next->data.id == "A003",
          "删除头结点后剩余结点仍正确连接");

    // 8. 删除尾结点与不存在的编号
    check(deleteById(list, "A003"), "删除尾结点 A003 返回 true");
    check(list.size == 1 && list.head == middle && middle->next == nullptr,
          "删尾后只剩 A002，next 为 nullptr");
    check(findById(list, "A003") == nullptr, "删除后按编号查不到 A003");
    ItemNode* only = list.head;
    check(!deleteById(list, "A999"), "删除不存在的编号返回 false");
    check(list.head == only && list.size == 1, "删除不存在编号不改变链表");

    // 9. 删除唯一结点
    check(deleteById(list, "A002"), "删除唯一结点 A002 返回 true");
    check(list.head == nullptr && list.size == 0 && isEmpty(list),
          "删除唯一结点后恢复为空表且 size 为 0");
    check(findById(list, "A002") == nullptr, "删除后按编号查不到 A002");

    // 10. 删除中间结点，并验证删除后可以再次使用原编号插入
    Item x = makeItem("A010", "第一项", 10.00, 1);
    Item y = makeItem("A020", "第二项", 20.00, 2);
    Item z = makeItem("A030", "第三项", 30.00, 3);
    insertTail(list, x);
    insertTail(list, y);
    insertTail(list, z);
    ItemNode* first = list.head;
    ItemNode* last = list.head->next->next;
    check(deleteById(list, "A020"), "删除中间结点 A020 返回 true");
    check(list.head == first && first->next == last && last->next == nullptr &&
          list.size == 2, "删中间结点后首尾正确相连，size 为 2");
    check(findById(list, "A020") == nullptr, "删除后按编号查不到 A020");
    Item again = makeItem("A020", "重新上架", 22.00, 2);
    check(insertTail(list, again), "删除后原编号 A020 可以重新插入");
    check(list.size == 3 && last->next != nullptr && last->next->data.id == "A020" &&
          last->next->next == nullptr, "重新插入的 A020 位于表尾且连接正确");

    // 11. 销毁非空链表，并验证重复销毁安全
    destroyList(list);
    check(list.head == nullptr && list.size == 0 && isEmpty(list),
          "销毁后 head 为空、size 为 0");
    destroyList(list);
    check(list.head == nullptr && list.size == 0 && isEmpty(list),
          "对空表再次销毁不崩溃");
    check(insertTail(list, makeItem("A100", "重新开始", 1.00, 1)) && list.size == 1,
          "销毁后的链表可以重新插入");
    destroyList(list);

    cout << "\n测试结束：通过 " << passed << " 项，失败 " << failed << " 项。\n";
    return failed == 0 ? 0 : 1;
}