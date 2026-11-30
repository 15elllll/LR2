//5 вариант контрольная по ударениям 
#include <iostream>
#include <string>
#include <cctype>
#include <sstream>
#include "lr1/array.h"

using namespace std;

bool contains(const DynamicArray& arr, const string& word) {
    int len = getLength(arr);
    for (int i = 0; i < len; i++) {
        if (getElement(arr, i) == word) return true;
    }
    return false;
}

string toLowerStr(string s) {
    for (size_t i = 0; i < s.size(); ++i) {
        s[i] = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}

int countUpper(const string& s) {
    int cnt = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (isupper(static_cast<unsigned char>(s[i]))) cnt++;
    }
    return cnt;
}

int main() {
    setlocale(LC_ALL, "Russian");
    int n;
    cout << "количество слов в словаре: ";
    while (!(cin >> n) || n < 0) {
        cout << "ошибка, введите неотрицательное число: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    DynamicArray exactDict;
    DynamicArray lowerDict;
    createArray(exactDict, n > 0 ? n : 1);
    createArray(lowerDict, n > 0 ? n : 1);

    if (n > 0) {
        cout << "слова словаря: ";
        for (int i = 0; i < n; ++i) {
            string dictWord;
            cin >> dictWord;
            addToEnd(exactDict, dictWord);
            addToEnd(lowerDict, toLowerStr(dictWord));
        }
    }

    cin.ignore(10000, '\n');
    cout << "текст для проверки: ";
    string line;
    getline(cin, line);

    istringstream iss(line);
    int errors = 0;
    string textWord;
    while (iss >> textWord) {
        bool correct = true;
        if (countUpper(textWord) != 1) {
            correct = false;
        } else {
            string lw = toLowerStr(textWord);
            if (contains(lowerDict, lw)) {
                correct = contains(exactDict, textWord);
            }
        }
        if (!correct) errors++;
    }

    cout << "ошибок: " << errors << endl;

    destroyArray(exactDict);
    destroyArray(lowerDict);
    return 0;
}