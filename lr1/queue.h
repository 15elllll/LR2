#ifndef QUEUE_H
#define QUEUE_H
#include <string>
#include "ForwardList.h"
using namespace std;
struct Queue {
    Node* front;
    Node* rear;
    char name[20];
};
void CreateQueue(Queue* queue);
void QPush(Queue* q, string data);
string QPop(Queue* q);
string QGet(Queue* q);
void printQueue(Queue* q);
void DestroyQueue(Queue* queue);
#endif

