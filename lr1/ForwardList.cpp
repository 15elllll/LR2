#include "ForwardList.h"
#include <stdexcept>
#include <iostream>

void CreateFL(ForwardList& FList, string keyBegin) {
    FList.node = new Node{ keyBegin, nullptr };
}

void AdddToEnd(ForwardList& FList, string key) {
    Node* newNode = new Node{ key, nullptr };
    if (FList.node == nullptr) {
        FList.node = newNode;
        return;
    }
    Node* current = FList.node;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

void AdddToBeginning(ForwardList& FList, string key) {
    Node* newNode = new Node{ key, FList.node };
    FList.node = newNode;
}

bool DdeleteByValue(ForwardList& FList, string value) {
    if (FList.node == nullptr) return false;
    if (FList.node->key == value) {
        Node* temp = FList.node;
        FList.node = FList.node->next;
        delete temp;
        return true;
    }
    Node* current = FList.node;
    while (current->next != nullptr && current->next->key != value) {
        current = current->next;
    }
    if (current->next != nullptr && current->next->key == value) {
        Node* nodeToDelete = current->next;
        current->next = nodeToDelete->next;
        delete nodeToDelete;
        return true;
    }
    return false;
}

Node* FinddNodeByValue(const ForwardList& FList, string value) {
    Node* current = FList.node;
    while (current != nullptr) {
        if (current->key == value) return current;
        current = current->next;
    }
    return nullptr;
}

void PrinttList(const ForwardList& FList) {
    if (FList.node == nullptr) {
        cout << "Односвязный список " << FList.name << " пуст" << endl;
        return;
    }
    cout << "Односвязный список " << FList.name << ": ";
    Node* current = FList.node;
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

string FGet(const ForwardList& FList) {
    if (FList.node == nullptr) throw runtime_error("Список пуст");
    return FList.node->key;
}

void DestroyForwardList(ForwardList& list) {
    Node* current = list.node;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    list.node = nullptr;
}

