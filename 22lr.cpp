// Задание 2: АТД Множество (на основе структур из ЛР №1)
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstring>
#include "lr1/array.h"
#include "lr1/ForwardList.h"

using namespace std;

class HashSet {
private:
    static const int TABLE_SIZE = 1009;
    ForwardList* buckets; 
    DynamicArray keys;    

    int hashFunc(const string& key) const {
        unsigned int h = 0;
        for (unsigned char c : key) {
            h = (h * 31 + c) % TABLE_SIZE;
        }
        return static_cast<int>(h);
    }

    int findKeyIndex(const string& val) const {
        int len = getLength(keys);
        for (int i = 0; i < len; i++) {
            if (getElement(keys, i) == val) return i;
        }
        return -1;
    }

public:
    HashSet() {
        createArray(keys, 32);
        buckets = new ForwardList[TABLE_SIZE];
        for (int i = 0; i < TABLE_SIZE; i++) {
            buckets[i].node = nullptr;
            strcpy(buckets[i].name, "bucket");
        }
    }

    HashSet(const HashSet&) = delete;
    HashSet& operator=(const HashSet&) = delete;

    ~HashSet() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            DestroyForwardList(buckets[i]);
        }
        delete[] buckets;
        destroyArray(keys);
    }

    //проверка наличия элемента за O(1)
    bool setAt(const string& val) const {
        int idx = hashFunc(val);
        return FinddNodeByValue(buckets[idx], val) != nullptr;
    }

    //добавление элемента за O(1)
    void setAdd(const string& val) {
        if (setAt(val)) return;
        int idx = hashFunc(val);
        if (buckets[idx].node == nullptr) {
            CreateFL(buckets[idx], val);
        } else {
            AdddToBeginning(buckets[idx], val);
        }
        addToEnd(keys, val);
    }

    //удаление элемента за O(1)
    void setDel(const string& val) {
        int idx = hashFunc(val);
        if (DdeleteByValue(buckets[idx], val)) {
            int kIdx = findKeyIndex(val);
            if (kIdx != -1) {
                removeAtIndex(keys, kIdx);
            }
        }
    }

    void loadFromFile(const string& path) {
        ifstream in(path);
        if (!in.is_open()) return;
        string item;
        while (in >> item) {
            setAdd(item);
        }
    }

    void saveToFile(const string& path) const {
        ofstream out(path);
        if (!out.is_open()) {
            cout << "Ошибка открытия файла для записи: " << path << endl;
            return;
        }
        int len = getLength(keys);
        for (int i = 0; i < len; i++) {
            out << getElement(keys, i) << "\n";
        }
    }

    void printAll() const {
        int len = getLength(keys);
        cout << "Множество (" << len << "): ";
        if (len == 0) {
            cout << "(пусто)";
        } else {
            for (int i = 0; i < len; i++) {
                cout << getElement(keys, i) << (i < len - 1 ? " " : "");
            }
        }
        cout << endl;
    }
};

void executeQuery(HashSet& mySet, const string& query, const string& filePath, bool saveImmediately) {
    istringstream iss(query);
    string cmd, val;
    iss >> cmd;
    if (cmd.empty()) return;

    if (cmd == "SETADD") {
        if (!(iss >> val)) {
            cout << "Ошибка: укажите элемент после SETADD" << endl;
            return;
        }
        mySet.setAdd(val);
        if (saveImmediately) mySet.saveToFile(filePath);
        cout << val << endl;
    } else if (cmd == "SETDEL") {
        if (!(iss >> val)) {
            cout << "Ошибка: укажите элемент после SETDEL" << endl;
            return;
        }
        mySet.setDel(val);
        if (saveImmediately) mySet.saveToFile(filePath);
        cout << "Удалено (если существовало): " << val << endl;
    } else if (cmd == "SET_AT") {
        if (!(iss >> val)) {
            cout << "Ошибка: укажите элемент после SET_AT" << endl;
            return;
        }
        cout << (mySet.setAt(val) ? "TRUE" : "FALSE") << endl;
    } else if (cmd == "PRINT") {
        mySet.printAll();
    } else {
        cout << "Неизвестная команда: " << cmd << endl;
    }
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "");

    string filePath = "set.data";
    string query = "";
    bool hasQuery = false;

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) {
            filePath = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            query = argv[++i];
            if (query.length() >= 2 && query[0] == '\'' && query[query.length() - 1] == '\'') {
                query = query.substr(1, query.length() - 2);
            }
            hasQuery = true;
        }
    }

    HashSet mySet;
    mySet.loadFromFile(filePath);

    // Режим выполнения одного запроса из командной строки (по заданию)
    if (hasQuery) {
        executeQuery(mySet, query, filePath, true);
        return 0;
    }

    // Интерактивный режим (если запущено без --query)
    cout << "АТД Множество запущено. Файл: " << filePath << endl;
    cout << "Команды: SETADD <val>, SETDEL <val>, SET_AT <val>, PRINT, EXIT\n";
    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        if (line == "EXIT" || line == "exit") break;
        executeQuery(mySet, line, filePath, true);
    }

    return 0;
}