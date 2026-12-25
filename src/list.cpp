#include "item.h"

void initList(ItemList& list) {
    list.head = nullptr;
    list.size = 0;
}

bool isEmpty(const ItemList& list) {
    return list.head == nullptr;
}

int getSize(const ItemList& list) {
    return list.size;
}

ItemNode* findById(const ItemList& list, const std::string& id) {
    ItemNode* cur = list.head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}