#include "stack.h"
#include <stdexcept>
#include <iostream>

void CreateStack(Stack* stackk) {
    stackk->head = nullptr;
}

void push(Stack* st, string data) {
    Node* newNode = new Node{ data, st->head };
    st->head = newNode;
}

string pop(Stack* st) {
    if (st->head == nullptr) throw runtime_error("Извлечение из пустого стека");
    Node* temp = st->head;
    string data = temp->key;
    st->head = st->head->next;
    delete temp;
    return data;
}

string SGet(Stack* st) {
    if (st->head == nullptr) throw runtime_error("Стек пустой");
    return st->head->key;
}

void printStack(Stack* st) {
    if (st->head == nullptr) {
        cout << "Стек " << st->name << " пустой" << endl;
        return;
    }
    cout << "Стек " << st->name << ": ";
    Node* current = st->head;
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

void DestroyStack(Stack* stack) {
    while (stack->head != nullptr) {
        Node* temp = stack->head;
        stack->head = stack->head->next;
        delete temp;
    }
}

