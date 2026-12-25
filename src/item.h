#pragma once
#include <string>

struct Item {
    std::string id;
    std::string name;
    std::string category;
    double price = 0.0;
    int stock = 0;
    std::string condition;
    std::string listedDate;
    int warningValue = 0;
    std::string remark;
};

struct ItemNode {
    Item data;
    ItemNode* next = nullptr;
};

struct ItemList {
    ItemNode* head = nullptr;
    int size = 0;
};

void initList(ItemList& list);
bool isEmpty(const ItemList& list);
int getSize(const ItemList& list);
ItemNode* findById(const ItemList& list, const std::string& id);
bool insertTail(ItemList& list, const Item& item);
bool deleteById(ItemList& list, const std::string& id);
bool modifyById(ItemList& list, const std::string& id, const Item& updated);
void printList(const ItemList& list);
void destroyList(ItemList& list);