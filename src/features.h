#pragma once

#include "item.h"
#include <string>
#include <vector>

// 按编号查询
void queryById(const ItemList& list, const std::string& id);

// 按名称模糊查询
std::vector<ItemNode*> searchByName(
    const ItemList& list,
    const std::string& keyword
);

// 按类别查询
std::vector<ItemNode*> searchByCategory(
    const ItemList& list,
    const std::string& category
);

// 打印查询结果
void printSearchResults(
    const std::vector<ItemNode*>& results
);

// 按价格排序
// ascending = true：升序
// ascending = false：降序
void sortByPrice(ItemList& list, bool ascending);

// 数量与金额统计
void printStatistics(const ItemList& list);
