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

    auto t1 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        lpTable.insert("key_" + to_string(i), "val_" + to_string(i));
    }
    for (int i = 0; i < N; i++) {
        lpTable.search("key_" + to_string(i), dummy);
    }
    auto t2 = chrono::high_resolution_clock::now();

    auto t3 = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) {
        dhTable.insert("key_" + to_string(i), "val_" + to_string(i));
    }
    for (int i = 0; i < N; i++) {
        dhTable.search("key_" + to_string(i), dummy);
    }
    auto t4 = chrono::high_resolution_clock::now();

    auto lpTime = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    auto dhTime = chrono::duration_cast<chrono::microseconds>(t4 - t3).count();

    cout << "Эмпирический тест (" << N << " вставок и поисков, заполнение 80%):\n";
    cout << "1. Линейное пробирование: " << lpTime << " мкс\n";
    cout << "2. Двойное хеширование:   " << dhTime << " мкс\n";

    return 0;
}