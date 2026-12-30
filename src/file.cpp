#include "file.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;
const string HEADER = "物品编号,名称,类别,价格,库存,成色,上架日期,预警值,备注";
// 检查数据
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
// 加载文件
bool loadItemsFromFile(ItemList& list, const string& fileName) {
    ifstream in(fileName);
    if (!in.is_open()) {
        cout << "文件打不开" << endl;
        return false;
    }
    string line;
    getline(in, line);
    if (line.size() >= 3 && line.substr(0, 3) == "\xEF\xBB\xBF") {
        line.erase(0, 3);
    }
    if (line != HEADER) {
        cout << "表头不对" << endl;
        return false;
    }
    destroyList(list);
    while (getline(in, line)) {
        if (line == "") continue;
        // 切分 9 个字段
        string fields[9];
        int start = 0;
        int index = 0;
        for (size_t i = 0; i < line.size(); i++) {
            if (line[i] == ',' && index < 8) {
                fields[index] = line.substr(start, i - start);
                index++;
                start = i + 1;
            }
        }
        fields[index] = line.substr(start);
        if (index != 8) {
            cout << "有一行列数不对，已跳过" << endl;
            continue;
        }
        Item item;
        item.id = fields[0];
        item.name = fields[1];
        item.category = fields[2];
        item.condition = fields[5];
        item.listedDate = fields[6];
        item.remark = fields[8];
        try {
            item.price = stod(fields[3]);
            item.stock = stoi(fields[4]);
            item.warningValue = stoi(fields[7]);
        } catch (...) {
            cout << "有一条数字格式不对，已跳过" << endl;
            continue;
        }
        if (item.price < 0 || item.stock < 0) {
            cout << "价格或库存不能为负数，已跳过" << endl;
            continue;
        }
        if (!checkItem(item)) {
            cout << "有一条数据格式不对，已跳过" << endl;
            continue;
        }
        if (findById(list, item.id) != nullptr) {
            cout << "编号重复，已跳过" << endl;
            continue;
        }
        insertTail(list, item);
    }
    in.close();
    cout << "加载完成" << endl;
    return true;
}
// 保存文件
bool saveItemsToFile(const ItemList& list, const string& fileName) {
    ofstream out(fileName);
    if (!out.is_open()) {
        cout << "文件保存失败" << endl;
        return false;
    }
    out << "\xEF\xBB\xBF" << HEADER << endl;
    out << fixed << setprecision(2);
    ItemNode* p = list.head;
    while (p != nullptr) {
        out << p->data.id << ","
            << p->data.name << ","
            << p->data.category << ","
            << p->data.price << ","
            << p->data.stock << ","
            << p->data.condition << ","
            << p->data.listedDate << ","
            << p->data.warningValue << ","
            << p->data.remark << endl;
        p = p->next;
    }
    out.close();
    cout << "保存成功" << endl;
    return true;
}
