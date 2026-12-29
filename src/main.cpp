#include "item.h"
#include "features.h"
#include "alert.h"
#include "file.h"

#include <windows.h>
#include <iostream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

bool isValidId(const string& id) {
    if (id.empty()) return false;
    for (unsigned char c : id) {
        if (!isalnum(c) && c != '-') return false;
    }
    return true;
}

bool isValidCategory(const string& c) {
    return c == "图书" || c == "文具" || c == "数码" ||
           c == "生活用品" || c == "运动器材" || c == "其他";
}

bool isValidCondition(const string& c) {
    return c == "全新" || c == "九成新" || c == "八成新" ||
           c == "七成新" || c == "其他";
}

bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

bool isValidDate(const string& s) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    int y = stoi(s.substr(0, 4));
    int m = stoi(s.substr(5, 2));
    int d = stoi(s.substr(8, 2));
    if (y < 1900 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (isLeapYear(y)) days[1] = 29;
    return d >= 1 && d <= days[m - 1];
}

bool isValidRemark(const string& r) {
    for (char c : r) {
        if (c == ',' || c == '\n' || c == '\r') return false;
    }
    return true;
}

bool hasValidPriceFormat(const string& s, double& out) {
    if (s.empty()) return false;
    bool dot = false;
    int decimals = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '.') {
            if (dot || i == 0 || i + 1 == s.size()) return false;
            dot = true;
        } else if (isdigit(static_cast<unsigned char>(c))) {
            if (dot) decimals++;
        } else {
            return false;
        }
    }
    if (decimals > 2) return false;
    try {
        out = stod(s);
    } catch (...) {
        return false;
    }
    return out >= 0.0;
}

int readIntMin(const string& prompt, int minVal) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) return minVal;
        size_t b = s.find_first_not_of(" \t");
        size_t e = s.find_last_not_of(" \t");
        if (b == string::npos) {
            cout << "输入不能为空，请重试。\n";
            continue;
        }
        s = s.substr(b, e - b + 1);
        try {
            size_t pos = 0;
            int val = stoi(s, &pos);
            if (pos != s.size()) {
                cout << "请输入合法整数。\n";
                continue;
            }
            if (val < minVal) {
                cout << "数值不能小于 " << minVal << "，请重试。\n";
                continue;
            }
            return val;
        } catch (...) {
            cout << "请输入合法整数。\n";
        }
    }
}

Item readItemFields(bool isModify, const string& fixedId = "") {
    Item it;
    if (isModify) {
        it.id = fixedId;
    } else {
        while (true) {
            cout << "物品编号（字母/数字/连字符）: ";
            getline(cin, it.id);
            if (isValidId(it.id)) break;
            cout << "编号非法，请重试。\n";
        }
    }

    while (true) {
        cout << "名称: ";
        getline(cin, it.name);
        if (!it.name.empty()) break;
        cout << "名称不能为空。\n";
    }

    while (true) {
        cout << "类别（图书/文具/数码/生活用品/运动器材/其他）: ";
        getline(cin, it.category);
        if (isValidCategory(it.category)) break;
        cout << "类别非法，请重试。\n";
    }

    while (true) {
        cout << "价格（>=0，最多两位小数）: ";
        string p;
        getline(cin, p);
        if (hasValidPriceFormat(p, it.price)) break;
        cout << "价格非法，请重试。\n";
    }

    it.stock = readIntMin("库存（>=0）: ", 0);

    while (true) {
        cout << "成色（全新/九成新/八成新/七成新/其他）: ";
        getline(cin, it.condition);
        if (isValidCondition(it.condition)) break;
        cout << "成色非法，请重试。\n";
    }

    while (true) {
        cout << "上架日期（YYYY-MM-DD）: ";
        getline(cin, it.listedDate);
        if (isValidDate(it.listedDate)) break;
        cout << "日期非法，请重试。\n";
    }

    it.warningValue = readIntMin("预警值（正整数）: ", 1);

    while (true) {
        cout << "备注（可为空，不可含逗号/换行）: ";
        getline(cin, it.remark);
        if (isValidRemark(it.remark)) break;
        cout << "备注含非法字符，请重试。\n";
    }

    return it;
}

void printMenu() {
    cout << "\n===== 校园闲置物品管理系统 =====\n"
         << "1. 显示全部物品\n"
         << "2. 增加物品\n"
         << "3. 删除物品\n"
         << "4. 修改物品\n"
         << "5. 按名称查询\n"
         << "6. 按类别查询\n"
         << "7. 库存预警显示\n"
         << "8. 导出补货清单\n"
         << "9. 加载数据文件\n"
         << "10. 按编号查询\n"
         << "11. 按价格排序\n"
         << "12. 统计\n"
         << "13. 保存数据\n"
         << "0. 退出\n"
         << "请选择: ";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    ItemList list;
    initList(list);

    string line;
    while (true) {
        printMenu();
        if (!getline(cin, line)) break;

        if (line == "0") break;

        if (line == "1") {
            printList(list);
        } else if (line == "2") {
            Item it = readItemFields(false);
            if (insertTail(list, it)) {
                cout << "增加成功。\n";
            } else {
                cout << "增加失败：编号重复或内存不足。\n";
            }
        } else if (line == "3") {
            cout << "请输入要删除的编号: ";
            string id;
            getline(cin, id);
            if (deleteById(list, id)) cout << "删除成功。\n";
            else cout << "删除失败：未找到该编号。\n";
        } else if (line == "4") {
            cout << "请输入要修改的编号: ";
            string id;
            getline(cin, id);
            if (findById(list, id) == nullptr) {
                cout << "修改失败：未找到该编号。\n";
            } else {
                Item updated = readItemFields(true, id);
                if (modifyById(list, id, updated)) cout << "修改成功。\n";
                else cout << "修改失败。\n";
            }
        } else if (line == "5") {
            cout << "请输入名称关键字: ";
            string kw;
            getline(cin, kw);
            auto res = searchByName(list, kw);
            printSearchResults(res);
        } else if (line == "6") {
            cout << "请输入类别: ";
            string cat;
            getline(cin, cat);
            auto res = searchByCategory(list, cat);
            printSearchResults(res);
        } else if (line == "7") {
            showLowStockAlerts(list);
        } else if (line == "8") {
            cout << "请输入导出文件路径（如 tests/low_stock_export.csv）: ";
            string path;
            getline(cin, path);
            if (exportLowStockAlerts(list, path)) cout << "导出成功。\n";
            else cout << "导出失败：无法写入文件。\n";
            } else if (line == "9") {
            cout << "请输入要加载的文件路径（例如 data/items.csv）: ";
            string path;
            getline(cin, path);
            if (loadItemsFromFile(list, path)) {cout << "加载成功。\n";
        }else cout << "加载失败，请检查文件路径或格式。\n";
        } else if (line == "10") {
            cout << "请输入要查询的物品编号: ";
            string id;
            getline(cin, id);
            if (findById(list, id) == nullptr) cout << "未找到该编号的物品。\n";
            else queryById(list, id);
        } else if (line == "11") {
            cout << "请选择排序方式（1-升序，2-降序）: ";
            string order;
            getline(cin, order);
            if (order == "1") {
                sortByPrice(list, true);
                cout << "已按价格升序排序。\n";
            } else if (order == "2") {
                sortByPrice(list, false);
                cout << "已按价格降序排序。\n";
            } else {
                cout << "无效排序方式。\n";
            }
        } else if (line == "12") {
            printStatistics(list);
        } else if (line == "13") {
            cout << "请输入保存文件路径（例如 data/items.csv）: ";
            string path;
            getline(cin, path);
            if (saveItemsToFile(list, path)) cout << "保存成功。\n";
            else cout << "保存失败，请检查路径。\n";
            } else {
            cout << "无效选择，请输入 0-13 的数字。\n";
        }
    }

    destroyList(list);
    cout << "已退出系统。\n";
    return 0;
}
