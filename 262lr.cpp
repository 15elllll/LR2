// 5 вариант кол-во сотрудников
#include <iostream>
#include <string>
#include "hash_table.h"
#include "lr1/array.h"

using namespace std;

int getEmployeeIndex(const DoubleHashingHashTable& empMap, const string& name) {
    string idxStr;
    if (empMap.search(name, idxStr)) {
        return stoi(idxStr);
    }
    return -1;
}

int countSubordinates(int u, DynamicArray* subordinates, const DynamicArray& names,
                      const DoubleHashingHashTable& empMap, int* memo) {
    if (memo[u] != -1) return memo[u];

    int total = 0;
    int directCount = getLength(subordinates[u]);
    for (int i = 0; i < directCount; i++) {
        string childName = getElement(subordinates[u], i);
        int childIdx = getEmployeeIndex(empMap, childName);
        total += 1 + countSubordinates(childIdx, subordinates, names, empMap, memo);
    }

    memo[u] = total;
    return total;
}

int main() {
    setlocale(LC_ALL, "");
    int m;
    cout << "Введите количество пар (сотрудник менеджер): ";
    while (!(cin >> m) || m <= 0) {
        cout << "Ошибка. Введите положительное число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    DoubleHashingHashTable empMap(1009);
    DynamicArray names;
    createArray(names, m * 2);

    DynamicArray rawEmp;
    DynamicArray rawMgr;
    createArray(rawEmp, m);
    createArray(rawMgr, m);

    cout << "Введите пары <Сотрудник> <Менеджер>:\n";
    for (int i = 0; i < m; i++) {
        string emp, mgr;
        cin >> emp >> mgr;
        addToEnd(rawEmp, emp);
        addToEnd(rawMgr, mgr);

        if (getEmployeeIndex(empMap, emp) == -1) {
            empMap.insert(emp, to_string(getLength(names)));
            addToEnd(names, emp);
        }
        if (getEmployeeIndex(empMap, mgr) == -1) {
            empMap.insert(mgr, to_string(getLength(names)));
            addToEnd(names, mgr);
        }
    }

    int totalEmployees = getLength(names);
    DynamicArray* subordinates = new DynamicArray[totalEmployees];
    for (int i = 0; i < totalEmployees; i++) {
        createArray(subordinates[i], 4);
    }

    for (int i = 0; i < m; i++) {
        string emp = getElement(rawEmp, i);
        string mgr = getElement(rawMgr, i);
        if (emp != mgr) {
            int mgrIdx = getEmployeeIndex(empMap, mgr);
            addToEnd(subordinates[mgrIdx], emp);
        }
    }

    int* memo = new int[totalEmployees];
    for (int i = 0; i < totalEmployees; i++) memo[i] = -1;

    cout << "Вывод: ";
    for (int i = 0; i < totalEmployees; i++) {
        string name = getElement(names, i);
        int cnt = countSubordinates(i, subordinates, names, empMap, memo);
        cout << name << "-" << cnt << (i < totalEmployees - 1 ? ", " : "\n");
    }

    delete[] memo;
    for (int i = 0; i < totalEmployees; i++) destroyArray(subordinates[i]);
    delete[] subordinates;
    destroyArray(rawEmp);
    destroyArray(rawMgr);
    destroyArray(names);

    return 0;
}