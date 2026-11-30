// 5 вариант инопланетный геном
#include <iostream>
#include <string>
#include <cctype>
#include <cstring>
#include "lr1/ForwardList.h"

using namespace std;

class HashSet {
private:
    static const int TABLE_SIZE = 1009;
    ForwardList* buckets;

    int hashFunc(const string& key) const {
        unsigned int h = 0;
        for (unsigned char c : key) {
            h = (h * 31 + c) % TABLE_SIZE;
        }
        return static_cast<int>(h);
    }

public:
    HashSet() {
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
    }

    bool setAt(const string& val) const {
        int idx = hashFunc(val);
        return FinddNodeByValue(buckets[idx], val) != nullptr;
    }

    void setAdd(const string& val) {
        if (setAt(val)) return;
        int idx = hashFunc(val);
        if (buckets[idx].node == nullptr) {
            CreateFL(buckets[idx], val);
        } else {
            AdddToBeginning(buckets[idx], val);
        }
    }
};

bool isValidGenome(const string& g) {
    if (g.empty()) return false;
    for (unsigned char c : g) {
        if (!isalpha(c)) return false;
    }
    return true;
}

string toUpperStr(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        s[i] = static_cast<char>(toupper(static_cast<unsigned char>(s[i])));
    }
    return s;
}

int main() {
    setlocale(LC_ALL, "");
    string g1, g2;

    cout << "первый геном: ";
    while (!(cin >> g1) || !isValidGenome(g1)) {
        cout << "ошибка, введите латинские буквы: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cout << "второй геном: ";
    while (!(cin >> g2) || !isValidGenome(g2)) {
        cout << "ошибка, введите латинские буквы: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    g1 = toUpperStr(g1);
    g2 = toUpperStr(g2);

    HashSet secondGenomePairs;
    for (size_t i = 0; i + 1 < g2.size(); i++) {
        secondGenomePairs.setAdd(g2.substr(i, 2));
    }

    int closeness = 0;
    for (size_t i = 0; i + 1 < g1.size(); i++) {
        if (secondGenomePairs.setAt(g1.substr(i, 2))) {
            closeness++;
        }
    }

    cout << "близость: " << closeness << endl;
    return 0;
}