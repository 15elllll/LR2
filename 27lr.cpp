//1 вариант LRU кэш
#include <iostream>
#include <string>
#include <sstream>
#include <cstring>
#include "lr1/DoubleList.h"
#include "hash_table.h"

using namespace std;

class LRUCache {
private:
    int capacity;
    int currentSize;
    DoubleList orderList;
    DoubleHashingHashTable values;

public:
    LRUCache(int cap) : capacity(cap), currentSize(0), values(1009) {
        orderList.head = nullptr;
        orderList.tail = nullptr;
        strcpy(orderList.name, "lru_order");
    }

    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;

    ~LRUCache() {
        DestroyDoubleList(orderList);
    }

    int get(int key) {
        string keyStr = to_string(key);
        string valStr;
        if (!values.search(keyStr, valStr)) {
            return -1;
        }
        // Перемещаем ключ в начало списка (самый свежий)
        DeleteByValueDL(orderList, keyStr);
        AddToBeginning(orderList, keyStr);
        return stoi(valStr);
    }

    void set(int key, int val) {
        string keyStr = to_string(key);
        string valStr = to_string(val);
        string existingVal;

        if (values.search(keyStr, existingVal)) {
            values.insert(keyStr, valStr);
            DeleteByValueDL(orderList, keyStr);
            AddToBeginning(orderList, keyStr);
            return;
        }

        if (currentSize >= capacity && orderList.tail != nullptr) {
            string lruKey = orderList.tail->key;
            DeleteTailDL(orderList);
            values.remove(lruKey);
            currentSize--;
        }

        values.insert(keyStr, valStr);
        AddToBeginning(orderList, keyStr);
        currentSize++;
    }
};

int main() {
    setlocale(LC_ALL, "");
    int cap;
    cout << "емкость кэша: ";
    while (!(cin >> cap) || cap <= 0) {
        cout << "ошибка, введите положительное число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    LRUCache lru(cap);
    cout << "доступные команды:\n SET <key> <val>\n GET <key>\n EXIT\n";
    cin.ignore(10000, '\n');

    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        istringstream iss(line);
        string cmd;
        iss >> cmd;
        if (cmd == "EXIT" || cmd == "exit") break;

        if (cmd == "SET") {
            int k, v;
            if (iss >> k >> v) {
                lru.set(k, v);
                cout << "ок" << endl;
            } else {
                cout << "ошибка: неверные аргументы" << endl;
            }
        } else if (cmd == "GET") {
            int k;
            if (iss >> k) {
                cout << "результат: " << lru.get(k) << endl;
            } else {
                cout << "ошибка: неверный аргумент" << endl;
            }
        } else if (!cmd.empty()) {
            cout << "неизвестная команда" << endl;
        }
    }
    return 0;
}