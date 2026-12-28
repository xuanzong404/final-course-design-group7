#include "item.h"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

const string HEADER = "物品编号,名称,类别,价格,库存,成色,上架日期,预警值,备注";

// 检查一条数据
bool checkItem(const Item& item) {
    if (item.id == "" || item.name == "") return false;

    if (item.category != "图书" && item.category != "文具" &&
        item.category != "数码" && item.category != "生活用品" &&
        item.category != "运动器材" && item.category != "其他") {
        return false;
    }

    if (item.condition != "全新" && item.condition != "九成新" &&
        item.condition != "八成新" && item.condition != "七成新" &&
        item.condition != "其他") {
        return false;
    }

    if (item.price < 0 || item.stock < 0 || item.warningValue <= 0) {
        return false;
    }

    if (item.listedDate.size() != 10 ||
        item.listedDate[4] != '-' || item.listedDate[7] != '-') {
        return false;
    }

    return true;
}
