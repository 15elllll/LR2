//1 вариант эмпирический тест 
#include <iostream>
#include <string>
#include <chrono>
#include "hash_table.h"
#include "lr1/array.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "");
    const int CAP = 10007;
    const int N = 8000;

    LinearProbingHashTable lpTable(CAP);
    DoubleHashingHashTable dhTable(CAP);
    string dummy;

    //вставка
    auto t1 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        lpTable.insert("key_" + to_string(i), "val_" + to_string(i));
    }
    auto t2 = chrono::high_resolution_clock::now();

    //поиск
    auto t3 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        lpTable.search("key_" + to_string(i), dummy);
    }
    auto t4 = chrono::high_resolution_clock::now();
    //вставка
    auto t5 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        dhTable.insert("key_" + to_string(i), "val_" + to_string(i));
    }
    auto t6 = chrono::high_resolution_clock::now();

    //поиск
    auto t7 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        dhTable.search("key_" + to_string(i), dummy);
    }
    auto t8 = chrono::high_resolution_clock::now();

    auto lpInsertTime = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    auto lpSearchTime = chrono::duration_cast<chrono::microseconds>(t4 - t3).count();

    auto dhInsertTime = chrono::duration_cast<chrono::microseconds>(t6 - t5).count();
    auto dhSearchTime = chrono::duration_cast<chrono::microseconds>(t8 - t7).count();

    cout << "Эмпирический тест (" << N << " элементов, заполнение 80%):\n\n";

    cout << "1. Линейное пробирование:\n";
    cout << "   - Вставка:   " << lpInsertTime << " мкс\n";
    cout << "   - Поиск:     " << lpSearchTime << " мкс\n";
    cout << "   - Коллизии:  " << lpTable.getCollisions() << "\n\n";

    cout << "2. Двойное хеширование:\n";
    cout << "   - Вставка:   " << dhInsertTime << " мкс\n";
    cout << "   - Поиск:     " << dhSearchTime << " мкс\n";
    cout << "   - Коллизии:  " << dhTable.getCollisions() << "\n";

    return 0;
}