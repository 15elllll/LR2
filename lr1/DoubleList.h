#ifndef DOUBLE_LIST_H
#define DOUBLE_LIST_H
#include <string>
using namespace std;
struct DNode {
    string key;
    DNode* next;
    DNode* prev;
};
struct DoubleList {
    DNode* head = nullptr;
    DNode* tail = nullptr;
    char name[20];
};
void CreateDL(DoubleList& DList, string keyBegin);
void AddToEnd(DoubleList& DList, string key);
void AddToBeginning(DoubleList& DList, string key);
string LGet(const DoubleList& DList);
void PrintList(const DoubleList& DList);
void DestroyDoubleList(DoubleList& list);
#endif

