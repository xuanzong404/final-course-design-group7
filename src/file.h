#pragma once
#include "item.h"
#include <string>

bool loadItemsFromFile(ItemList& list, const std::string& fileName);
bool saveItemsToFile(const ItemList& list, const std::string& fileName);
