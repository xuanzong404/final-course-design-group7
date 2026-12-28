#include "features.h"
#include <iostream>

// 按编号查询
void queryById(const ItemList& list, const std::string& id) {
    ItemNode* node = findById(list, id);

    if (node == nullptr) {
        std::cout << "未找到" << std::endl;
        return;
    }

    std::cout << "编号：" << node->data.id << std::endl;
    std::cout << "名称：" << node->data.name << std::endl;
    std::cout << "类别：" << node->data.category << std::endl;
    std::cout << "价格：" << node->data.price << std::endl;
    std::cout << "库存：" << node->data.stock << std::endl;
}

// 按名称模糊查询
std::vector<ItemNode*> searchByName(
    const ItemList& list,
    const std::string& keyword
) {
    std::vector<ItemNode*> results;

    ItemNode* current = list.head;
    while (current != nullptr) {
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
        std::cout << "编号：" << node->data.id << std::endl;
        std::cout << "名称：" << node->data.name << std::endl;
        std::cout << "类别：" << node->data.category << std::endl;
        std::cout << "价格：" << node->data.price << std::endl;
        std::cout << "库存：" << node->data.stock << std::endl;
        std::cout << "------------------------" << std::endl;
    }
}

// 按价格升序或降序排序
// 直接交换结点中的 Item 数据，不改变 next 和 size
void sortByPrice(ItemList& list, bool ascending) {
    // 空表或只有一个结点时无需排序
    if (list.head == nullptr || list.head->next == nullptr) {
        return;
    }

    bool swapped;

    do {
        swapped = false;

        ItemNode* current = list.head;

        while (current->next != nullptr) {
            bool needSwap = false;

            if (ascending) {
                // 升序：前面的价格大于后面的价格时交换
                needSwap = current->data.price > current->next->data.price;
            } else {
                // 降序：前面的价格小于后面的价格时交换
                needSwap = current->data.price < current->next->data.price;
            }

            if (needSwap) {
                Item temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = true;
            }

            current = current->next;
        }
    } while (swapped);
}

// 数量与金额统计
void printStatistics(const ItemList& list) {
    int itemCount = 0;
    int totalStock = 0;
    double totalValue = 0.0;
    double priceSum = 0.0;

    int bookCount = 0;
    int stationeryCount = 0;
    int digitalCount = 0;
    int dailyCount = 0;
    int sportsCount = 0;
    int otherCount = 0;

    ItemNode* current = list.head;

    while (current != nullptr) {
        itemCount++;
        totalStock += current->data.stock;
        totalValue += current->data.price * current->data.stock;
        priceSum += current->data.price;

        if (current->data.category == "图书") {
            bookCount++;
        } else if (current->data.category == "文具") {
            stationeryCount++;
        } else if (current->data.category == "数码") {
            digitalCount++;
        } else if (current->data.category == "生活用品") {
            dailyCount++;
        } else if (current->data.category == "运动器材") {
            sportsCount++;
        } else {
            otherCount++;
        }

        current = current->next;
    }

    std::cout << "===== 统计结果 =====" << std::endl;
    std::cout << "物品总数：" << itemCount << std::endl;
    std::cout << "库存总量：" << totalStock << std::endl;
    std::cout << "库存总价值：" << totalValue << std::endl;

    // 空表时不能除以 0
    if (itemCount > 0) {
        std::cout << "平均价格：" << priceSum / itemCount << std::endl;
    } else {
        std::cout << "平均价格：0" << std::endl;
    }

    std::cout << "图书数量：" << bookCount << std::endl;
    std::cout << "文具数量：" << stationeryCount << std::endl;
    std::cout << "数码数量：" << digitalCount << std::endl;
    std::cout << "生活用品数量：" << dailyCount << std::endl;
    std::cout << "运动器材数量：" << sportsCount << std::endl;
    std::cout << "其他数量：" << otherCount << std::endl;
}
