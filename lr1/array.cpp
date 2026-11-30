#include "array.h"
#include <stdexcept>
#include <iostream>

void createArray(DynamicArray& arr, int initialCapacity) {
    if (initialCapacity <= 0) initialCapacity = 1;
    arr.data = new string[initialCapacity];
    arr.capacity = initialCapacity;
    arr.size = 0;
}

void resizeIfNeeded(DynamicArray& arr) {
    if (arr.size >= arr.capacity) {
        int newCapacity = arr.capacity * 2;
        string* newData = new string[newCapacity];
        for (int i = 0; i < arr.size; i++) {
            newData[i] = arr.data[i];
        }
        delete[] arr.data;
        arr.data = newData;
        arr.capacity = newCapacity;
    }
}

void addToEnd(DynamicArray& arr, string value) {
    resizeIfNeeded(arr);
    arr.data[arr.size] = value;
    arr.size++;
}

void addAtIndex(DynamicArray& arr, int index, string value) {
    if (index < 0 || index > arr.size) {
        throw out_of_range("Индекс вне границ массива");
    }
    resizeIfNeeded(arr);
    for (int i = arr.size; i > index; i--) {
        arr.data[i] = arr.data[i - 1];
    }
    arr.data[index] = value;
    arr.size++;
}

void removeAtIndex(DynamicArray& arr, int index) {
    if (index < 0 || index >= arr.size) {
        throw out_of_range("Индекс вне границ массива");
    }
    for (int i = index; i < arr.size - 1; i++) {
        arr.data[i] = arr.data[i + 1];
    }
    arr.size--;
}

string getElement(const DynamicArray& arr, int index) {
    if (index < 0 || index >= arr.size) {
        throw out_of_range("Индекс вне границ массива");
    }
    return arr.data[index];
}

void setElement(DynamicArray& arr, int index, string value) {
    if (index < 0 || index >= arr.size) {
        throw out_of_range("Индекс вне границ массива");
    }
    arr.data[index] = value;
}

int getLength(const DynamicArray& arr) {
    return arr.size;
}

void printArray(const DynamicArray& arr) {
    if (arr.size == 0) {
        cout << "Массив " << arr.name << " пуст" << endl;
        return;
    }
    cout << "Массив " << arr.name << ": ";
    for (int i = 0; i < arr.size; i++) {
        cout << arr.data[i] << (i < arr.size - 1 ? " " : "");
    }
    cout << endl;
}

void destroyArray(DynamicArray& arr) {
    delete[] arr.data;
    arr.data = nullptr;
    arr.capacity = 0;
    arr.size = 0;
}

