#include "features.h"
#include <iostream>

// 按名称模糊查询
std::vector<ItemNode*> searchByName(
    const ItemList& list,
    const std::string& keyword
) {
    std::vector<ItemNode*> results;

    ItemNode* current = list.head;

    while (current != nullptr) {
        // 如果名称中包含关键字，就加入结果
        if (current->data.name.find(keyword) != std::string::npos) {
            results.push_back(current);
        }

        current = current->next;
    }

    return results;
}
