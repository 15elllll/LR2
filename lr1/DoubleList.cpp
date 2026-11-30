#include "DoubleList.h"
#include <stdexcept>
#include <iostream>

void CreateDL(DoubleList& DList, string keyBegin) {
    DNode* newNode = new DNode{ keyBegin, nullptr, nullptr };
    DList.head = newNode;
    DList.tail = newNode;
}

void AddToEnd(DoubleList& DList, string key) {
    DNode* newNode = new DNode{ key, nullptr, DList.tail };
    if (DList.head == nullptr) {
        DList.head = newNode;
        DList.tail = newNode;
        return;
    }
    DList.tail->next = newNode;
    DList.tail = newNode;
}

void AddToBeginning(DoubleList& DList, string key) {
    DNode* newNode = new DNode{ key, DList.head, nullptr };
    if (DList.head == nullptr) {
        DList.head = newNode;
        DList.tail = newNode;
        return;
    }
    DList.head->prev = newNode;
    DList.head = newNode;
}

string LGet(const DoubleList& DList) {
    if (DList.head == nullptr) throw runtime_error("Список пуст");
    return DList.head->key;
}

void PrintList(const DoubleList& DList) {
    if (DList.head == nullptr) {
        cout << "Двусвязный список " << DList.name << " пуст" << endl;
        return;
    }
    cout << "Двусвязный список " << DList.name << ": ";
    DNode* current = DList.head;
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

void DestroyDoubleList(DoubleList& list) {
    DNode* current = list.head;
    while (current != nullptr) {
        DNode* next = current->next;
        delete current;
        current = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
}

