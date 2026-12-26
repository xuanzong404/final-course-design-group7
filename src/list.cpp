#include "item.h"
#include <iostream>
using namespace std;


//初始化成空表
void initList(ItemList &list) {
    list.head = nullptr;
    list.size = 0;
}

//判断链表是否为空
bool isEmpty(const ItemList &list) {
    return list.head == nullptr;
}

//返回目前有多少条记录
int getSize(const ItemList &list) {
    return list.size;
}

//按照物品的编号找到对应的节点
ItemNode *findById(const ItemList &list, const std::string &id) {
    ItemNode *cur = list.head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

//在链表尾部增加一条物品记录
bool insertTail(ItemList &list, const Item &item) {
    //判断是否重复输入
    if (findById(list, item.id) != nullptr) {
        return false;
    }

    ItemNode *node = new ItemNode;
    node->data = item;
    node->next = nullptr;

    if (list.head == nullptr) {
        list.head = node;
    } else {
        ItemNode *last = list.head;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = node;
    }
    list.size++;

    return true;
}

//把所有物品输出到屏幕
void printList(const ItemList& list) {
    if (isEmpty(list)) {
        cout << "暂无物品记录" << endl;
        return;
    }
    ItemNode *cur = list.head;
    while (cur != nullptr) {
        cout << cur->data.id << "  "
          << cur->data.name << "  "
          << cur->data.price << "  "
          << cur->data.stock << endl;
        cur = cur->next;
    }

}

//在链表中找到编号为 id 的结点，把它从链表中删除，并释放它在内存中占用的空间。
bool deleteById(ItemList& list, const std::string& id) {
    ItemNode *cur = list.head;
    ItemNode *prev = nullptr;

    while (cur != nullptr && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }

    //没找到节点
    if (cur == nullptr)  return false;

    //找到节点
    if (prev == nullptr) {
        list.head = cur->next;
    }else {
        prev->next = cur->next;
    }
    delete cur;
    list.size--;
    return true;
}

//按编号 id 找到链表里的物品，并用 updated 中保存的新信息替换它。
//修改成功返回 true，找不到或不允许修改时返回 false。
bool modifyById(ItemList& list, const std::string& id, const Item& updated) {
    if (updated.id != id) return false;

    ItemNode * target = findById(list, id);
    if (target == nullptr) return false;

    target->data = updated;
    return true;
}

//程序退出前或重新加载数据前，把链表中所有用 new 创建的结点逐个 delete，避免内存泄漏。
void destroyList(ItemList& list) {
    ItemNode* cur = list.head;
    while (cur != nullptr) {
        ItemNode* next = cur->next;
        delete cur;
        cur = next;
    }
    list.head = nullptr;
    list.size = 0;
}