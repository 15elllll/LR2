#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>
#include "../lr1/array.h"

using namespace std;

enum SlotState {
    EMPTY = 0,
    OCCUPIED = 1,
    DELETED = 2
};

//хеш-таблица с линейным пробированием
class LinearProbingHashTable {
private:
    int capacity;
    int size;
    int collisions;
    DynamicArray keys;
    DynamicArray values;
    SlotState* states;

    int hash1(const string& key) const {
        unsigned int h = 0;
        for (unsigned char c : key) {
            h = (h * 31 + c) % capacity;
        }
        return static_cast<int>(h);
    }

public:
    LinearProbingHashTable(int cap = 10007) : capacity(cap), size(0), collisions(0) {
        createArray(keys, capacity);
        createArray(values, capacity);
        states = new SlotState[capacity];
        for (int i = 0; i < capacity; i++) {
            addToEnd(keys, "");
            addToEnd(values, "");
            states[i] = EMPTY;
        }
    }

    LinearProbingHashTable(const LinearProbingHashTable&) = delete;
    LinearProbingHashTable& operator=(const LinearProbingHashTable&) = delete;

    ~LinearProbingHashTable() {
        destroyArray(keys);
        destroyArray(values);
        delete[] states;
    }

    int getCollisions() const {
        return collisions;
    }

    bool insert(const string& key, const string& val) {
        if (size >= capacity) return false;
        int idx = hash1(key);
        int firstDeleted = -1;

        for (int i = 0; i < capacity; i++) {
            int pos = (idx + i) % capacity;
            if (states[pos] == OCCUPIED && getElement(keys, pos) == key) {
                setElement(values, pos, val);
                return true;
            }
            if (states[pos] == DELETED && firstDeleted == -1) {
                firstDeleted = pos;
            }
            if (states[pos] == EMPTY) {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                setElement(keys, target, key);
                setElement(values, target, val);
                states[target] = OCCUPIED;
                size++;
                return true;
            }
            collisions++;
        }
        return false;
    }

    bool search(const string& key, string& outVal) const {
        int idx = hash1(key);
        for (int i = 0; i < capacity; i++) {
            int pos = (idx + i) % capacity;
            if (states[pos] == EMPTY) return false;
            if (states[pos] == OCCUPIED && getElement(keys, pos) == key) {
                outVal = getElement(values, pos);
                return true;
            }
        }
        return false;
    }

    bool remove(const string& key) {
        int idx = hash1(key);
        for (int i = 0; i < capacity; i++) {
            int pos = (idx + i) % capacity;
            if (states[pos] == EMPTY) return false;
            if (states[pos] == OCCUPIED && getElement(keys, pos) == key) {
                states[pos] = DELETED;
                size--;
                return true;
            }
        }
        return false;
    }
};

//хеш-таблица с двойным хешированием
class DoubleHashingHashTable {
private:
    int capacity;
    int size;
    int collisions;
    DynamicArray keys;
    DynamicArray values;
    SlotState* states;

    int hash1(const string& key) const {
        unsigned int h = 0;
        for (unsigned char c : key) {
            h = (h * 31 + c) % capacity;
        }
        return static_cast<int>(h);
    }

    int hash2(const string& key) const {
        unsigned int h = 0;
        for (unsigned char c : key) {
            h = (h * 37 + c) % (capacity - 1);
        }
        return static_cast<int>(h) + 1;
    }

public:
    DoubleHashingHashTable(int cap = 10007) : capacity(cap), size(0), collisions(0) {
        createArray(keys, capacity);
        createArray(values, capacity);
        states = new SlotState[capacity];
        for (int i = 0; i < capacity; i++) {
            addToEnd(keys, "");
            addToEnd(values, "");
            states[i] = EMPTY;
        }
    }

    DoubleHashingHashTable(const DoubleHashingHashTable&) = delete;
    DoubleHashingHashTable& operator=(const DoubleHashingHashTable&) = delete;

    ~DoubleHashingHashTable() {
        destroyArray(keys);
        destroyArray(values);
        delete[] states;
    }

    int getCollisions() const {
        return collisions;
    }

    bool insert(const string& key, const string& val) {
        if (size >= capacity) return false;
        int h1 = hash1(key);
        int h2 = hash2(key);
        int firstDeleted = -1;

        for (int i = 0; i < capacity; i++) {
            int pos = (h1 + i * h2) % capacity;
            if (states[pos] == OCCUPIED && getElement(keys, pos) == key) {
                setElement(values, pos, val);
                return true;
            }
            if (states[pos] == DELETED && firstDeleted == -1) {
                firstDeleted = pos;
            }
            if (states[pos] == EMPTY) {
                int target = (firstDeleted != -1) ? firstDeleted : pos;
                setElement(keys, target, key);
                setElement(values, target, val);
                states[target] = OCCUPIED;
                size++;
                return true;
            }
            collisions++;
        }
        return false;
    }

    bool search(const string& key, string& outVal) const {
        int h1 = hash1(key);
        int h2 = hash2(key);
        for (int i = 0; i < capacity; i++) {
            int pos = (h1 + i * h2) % capacity;
            if (states[pos] == EMPTY) return false;
            if (states[pos] == OCCUPIED && getElement(keys, pos) == key) {
                outVal = getElement(values, pos);
                return true;
            }
        }
        return false;
    }

    bool remove(const string& key) {
        int h1 = hash1(key);
        int h2 = hash2(key);
        for (int i = 0; i < capacity; i++) {
            int pos = (h1 + i * h2) % capacity;
            if (states[pos] == EMPTY) return false;
            if (states[pos] == OCCUPIED && getElement(keys, pos) == key) {
                states[pos] = DELETED;
                size--;
                return true;
            }
        }
        return false;
    }
};

#endif