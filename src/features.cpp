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

// 按类别查询
std::vector<ItemNode*> searchByCategory(
    const ItemList& list,
    const std::string& category
) {
    std::vector<ItemNode*> results;

    ItemNode* current = list.head;

    while (current != nullptr) {
        if (current->data.category == category) {
            results.push_back(current);
        }

        current = current->next;
    }

    return results;
}

// 打印查询结果
void printSearchResults(
    const std::vector<ItemNode*>& results
) {
    if (results.empty()) {
        std::cout << "未找到" << std::endl;
        return;
    }

    for (const ItemNode* node : results) {
        std::cout << node->data.id << " "
                  << node->data.name << " "
                  << node->data.price << " "
                  << node->data.stock << std::endl;
    }
}
