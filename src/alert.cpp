#include "alert.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

namespace {

struct AlertNode {
    Item data;
    int need;
    AlertNode* next;
};

void collectAndSort(const ItemList& list, AlertNode*& head) {
    head = nullptr;
    ItemNode* cur = list.head;
    while (cur != nullptr) {
        const Item& it = cur->data;
        if (it.stock < it.warningValue) {
            int need = it.warningValue - it.stock;
            AlertNode* node = new AlertNode;
            node->data = it;
            node->need = need;
            node->next = nullptr;

            if (head == nullptr || need > head->need) {
                node->next = head;
                head = node;
            } else {
                AlertNode* p = head;
                while (p->next != nullptr && p->next->need >= need) {
                    p = p->next;
                }
                node->next = p->next;
                p->next = node;
            }
        }
        cur = cur->next;
    }
}

void destroyAlerts(AlertNode*& head) {
    while (head != nullptr) {
        AlertNode* nxt = head->next;
        delete head;
        head = nxt;
    }
}

}  // namespace

int countLowStockItems(const ItemList& list) {
    int c = 0;
    for (ItemNode* cur = list.head; cur != nullptr; cur = cur->next) {
        if (cur->data.stock < cur->data.warningValue) {
            c++;
        }
    }
    return c;
}

void showLowStockAlerts(const ItemList& list) {
    AlertNode* alerts = nullptr;
    collectAndSort(list, alerts);

    if (alerts == nullptr) {
        std::cout << "当前没有库存预警物品" << std::endl;
        return;
    }

    std::cout << std::left
              << std::setw(10) << "编号"
              << std::setw(20) << "名称"
              << std::setw(8)  << "库存"
              << std::setw(10) << "预警值"
              << std::setw(12) << "建议补货量" << std::endl;

    for (AlertNode* p = alerts; p != nullptr; p = p->next) {
        std::cout << std::left
                  << std::setw(10) << p->data.id
                  << std::setw(20) << p->data.name
                  << std::setw(8)  << p->data.stock
                  << std::setw(10) << p->data.warningValue
                  << std::setw(12) << p->need << std::endl;
    }

    destroyAlerts(alerts);
}

bool exportLowStockAlerts(const ItemList& list, const std::string& filePath) {
    AlertNode* alerts = nullptr;
    collectAndSort(list, alerts);

    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
    if (!out) {
        destroyAlerts(alerts);
        return false;
    }

    out << "\xEF\xBB\xBF";
    out << "物品编号,名称,类别,当前库存,预警值,建议补货量\r\n";

    for (AlertNode* p = alerts; p != nullptr; p = p->next) {
        out << p->data.id << ","
            << p->data.name << ","
            << p->data.category << ","
            << p->data.stock << ","
            << p->data.warningValue << ","
            << p->need << "\r\n";
    }
    out.close();

    bool ok = !out.fail();
    destroyAlerts(alerts);
    return ok;
}
