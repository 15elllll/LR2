#ifndef STACK_H
#define STACK_H
#include <string>
#include "ForwardList.h"
using namespace std;
struct Stack {
    Node* head;
    char name[20];
};
void CreateStack(Stack* stackk);
void push(Stack* st, string data);
string pop(Stack* st);
string SGet(Stack* st);
void printStack(Stack* st);
void DestroyStack(Stack* stack);
#endif

