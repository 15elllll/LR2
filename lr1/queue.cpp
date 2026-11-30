#include "queue.h"
#include <stdexcept>
#include <iostream>

void CreateQueue(Queue* queue) {
    queue->front = nullptr;
    queue->rear = nullptr;
}

void QPush(Queue* q, string data) {
    Node* newNode = new Node{ data, nullptr };
    if (q->rear == nullptr) {
        q->front = newNode;
        q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
}

string QPop(Queue* q) {
    if (q->front == nullptr) throw runtime_error("Извлечение из пустой очереди");
    Node* temp = q->front;
    string data = temp->key;
    q->front = q->front->next;
    if (q->front == nullptr) q->rear = nullptr;
    delete temp;
    return data;
}

string QGet(Queue* q) {
    if (q->front == nullptr) throw runtime_error("Очередь пустая");
    return q->front->key;
}

void printQueue(Queue* q) {
    if (q->front == nullptr) {
        cout << "Очередь " << q->name << " пустая" << endl;
        return;
    }
    cout << "Очередь " << q->name << ": ";
    Node* current = q->front;
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

void DestroyQueue(Queue* queue) {
    while (queue->front != nullptr) {
        Node* temp = queue->front;
        queue->front = queue->front->next;
        delete temp;
    }
    queue->rear = nullptr;
}

