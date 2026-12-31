#include "../src/item.h"
#include "../src/alert.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif
    ItemList list;
    initList(list);

    insertTail(list, Item{"A001", "高等数学教材", "图书", 25.00, 3, "九成新", "2026-09-01", 2, ""});
    insertTail(list, Item{"A002", "大学英语四级真题", "图书", 18.50, 1, "八成新", "2026-09-10", 5, ""});
    insertTail(list, Item{"B001", "中性笔套装", "文具", 9.90, 0, "全新", "2026-09-05", 3, ""});
    insertTail(list, Item{"E001", "羽毛球拍", "运动器材", 45.00, 2, "九成新", "2026-09-08", 2, ""});
    insertTail(list, Item{"E002", "跳绳", "运动器材", 12.00, 1, "八成新", "2026-09-12", 4, ""});

    cout << "== 预警记录数 ==" << countLowStockItems(list) << endl;
    cout << "== 屏幕预警输出 ==" << endl;
    showLowStockAlerts(list);

    bool ok = exportLowStockAlerts(list, "tests/alert_export_test.csv");
    cout << "== 导出结果: " << (ok ? "成功" : "失败") << " ==" << endl;

    destroyList(list);
    return 0;
}
