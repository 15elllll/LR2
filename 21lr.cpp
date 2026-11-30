// 5 вариант проверка порядка выполнения задач
#include <iostream>
#include <string>
#include "lr1/array.h" // array для хранения
#include "lr1/stack.h" // Stack для проверки

using namespace std;

int indexOf(const DynamicArray& arr, const string& val) {
    int len = getLength(arr);
    for (int i = 0; i < len; i++) {
        if (getElement(arr, i) == val) return i;
    }
    return -1;
}

int main() {
    setlocale(LC_ALL, "");
    int n;
    cout << "Введите количество задач: ";
    while (!(cin >> n) || n <= 0) {
        cout << "Ошибка. Введите положительное число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    DynamicArray tasks;
    createArray(tasks, n);

    cout << "Введите названия задач (через пробел):\n";
    for (int i = 0; i < n; i++) {
        string t;
        cin >> t;
        if (indexOf(tasks, t) == -1) {
            addToEnd(tasks, t);
        }
    }

    int count = getLength(tasks);

    int m;
    cout << "Введите количество зависимостей: ";
    while (!(cin >> m) || m < 0) {
        cout << "Ошибка. Введите неотрицательное число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    bool** adj = new bool*[count];
    for (int i = 0; i < count; i++) {
        adj[i] = new bool[count]();
    }

    cout << "Введите зависимости в формате <задача1> <задача2> :\n";
    for (int i = 0; i < m; i++) {
        string uName, vName;
        cin >> uName >> vName;
        int u = indexOf(tasks, uName);
        int v = indexOf(tasks, vName);

        if (u != -1 && v != -1) {
            adj[u][v] = true;
        } else {
            cout << "Предупреждение: одна из задач не найдена в списке, зависимость пропущена.\n";
        }
    }

    int* state = new int[count]();
    bool hasCycle = false;

    Stack st;
    CreateStack(&st);

    for (int start = 0; start < count && !hasCycle; start++) {
        if (state[start] != 0) continue;

        push(&st, to_string(start));

        while (st.head != nullptr && !hasCycle) {
            int curr = stoi(SGet(&st));

            if (state[curr] == 0) {
                state[curr] = 1;
            }

            bool pushedNext = false;
            for (int next = 0; next < count; next++) {
                if (adj[curr][next]) {
                    if (state[next] == 1) {
                        hasCycle = true;
                        break;
                    }
                    if (state[next] == 0) {
                        push(&st, to_string(next));
                        pushedNext = true;
                        break;
                    }
                }
            }

            if (!pushedNext && !hasCycle) {
                state[curr] = 2;
                pop(&st);
            }
        }
    }

    if (hasCycle) {
        cout << "Вывод: Невозможно\n";
    } else {
        cout << "Вывод: Возможно\n";
    }

    //освобождение всей выделенной памяти
    DestroyStack(&st);
    delete[] state;
    for (int i = 0; i < count; i++) {
        delete[] adj[i];
    }
    delete[] adj;
    destroyArray(tasks);

    return 0;
}