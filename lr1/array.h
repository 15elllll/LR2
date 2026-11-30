#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H
#include <string>
using namespace std;
struct DynamicArray {
    string* data;
    int capacity;
    int size;
    char name[20];
};
void createArray(DynamicArray& arr, int initialCapacity = 10);
void resizeIfNeeded(DynamicArray& arr);
void addToEnd(DynamicArray& arr, string value);
void addAtIndex(DynamicArray& arr, int index, string value);
void removeAtIndex(DynamicArray& arr, int index);
string getElement(const DynamicArray& arr, int index);
void setElement(DynamicArray& arr, int index, string value);
int getLength(const DynamicArray& arr);
void printArray(const DynamicArray& arr);
void destroyArray(DynamicArray& arr);
#endif

