#pragma once
#include "item.h"
#include <string>

void showLowStockAlerts(const ItemList& list);
int countLowStockItems(const ItemList& list);
bool exportLowStockAlerts(const ItemList& list, const std::string& filePath);
