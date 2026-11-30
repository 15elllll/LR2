#ifndef FORWARD_LIST_H
#define FORWARD_LIST_H
#include <string>
using namespace std;
struct Node {
    string key;
    Node* next;
};
struct ForwardList {
    Node* node = nullptr;
    char name[20];
};
void CreateFL(ForwardList& FList, string keyBegin);
void AdddToEnd(ForwardList& FList, string key);
void AdddToBeginning(ForwardList& FList, string key);
bool DdeleteByValue(ForwardList& FList, string value);
Node* FinddNodeByValue(const ForwardList& FList, string value);
void PrinttList(const ForwardList& FList);
string FGet(const ForwardList& FList);
void DestroyForwardList(ForwardList& list);
#endif

