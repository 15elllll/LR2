#include "database.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <cstring>
#include <stdexcept>

using namespace std;

void InitDatabase(Database& db) {
    db.arrayCount = 0;
    db.forwardListCount = 0;
    db.doubleListCount = 0;
    db.stackCount = 0;
    db.queueCount = 0;
    db.treeCount = 0;
}

DynamicArray* FindArray(Database& db, const char* name) {
    for (int i = 0; i < db.arrayCount; i++) {
        if (strcmp(db.arrays[i].name, name) == 0) return &db.arrays[i];
    }
    return nullptr;
}

ForwardList* FindForwardList(Database& db, const char* name) {
    for (int i = 0; i < db.forwardListCount; i++) {
        if (strcmp(db.forwardLists[i].name, name) == 0) return &db.forwardLists[i];
    }
    return nullptr;
}

DoubleList* FindDoubleList(Database& db, const char* name) {
    for (int i = 0; i < db.doubleListCount; i++) {
        if (strcmp(db.doubleLists[i].name, name) == 0) return &db.doubleLists[i];
    }
    return nullptr;
}

Stack* FindStack(Database& db, const char* name) {
    for (int i = 0; i < db.stackCount; i++) {
        if (strcmp(db.stacks[i].name, name) == 0) return &db.stacks[i];
    }
    return nullptr;
}

Queue* FindQueue(Database& db, const char* name) {
    for (int i = 0; i < db.queueCount; i++) {
        if (strcmp(db.queues[i].name, name) == 0) return &db.queues[i];
    }
    return nullptr;
}

AVLTree* FindTree(Database& db, const char* name) {
    for (int i = 0; i < db.treeCount; i++) {
        if (strcmp(db.trees[i].name, name) == 0) return &db.trees[i];
    }
    return nullptr;
}

void countNodes(const AVLTree* tree, TNode* node, int& count) {
    if (node != nullptr) {
        countNodes(tree, node->left, count);
        count++;
        countNodes(tree, node->right, count);
    }
}

void saveNodes(const AVLTree* tree, TNode* node, ofstream& file) {
    if (node != nullptr) {
        saveNodes(tree, node->left, file);
        file << node->key << " ";
        saveNodes(tree, node->right, file);
    }
}

void SaveDatabaseToFile(const Database& db, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи: " << filename << endl;
        return;
    }

    file << "ARRAYS " << db.arrayCount << endl;
    for (int i = 0; i < db.arrayCount; i++) {
        file << db.arrays[i].name << " " << db.arrays[i].size << " ";
        for (int j = 0; j < db.arrays[i].size; j++) file << db.arrays[i].data[j] << " ";
        file << endl;
    }

    file << "FORWARD_LISTS " << db.forwardListCount << endl;
    for (int i = 0; i < db.forwardListCount; i++) {
        file << db.forwardLists[i].name << " ";
        Node* current = db.forwardLists[i].node;
        int count = 0;
        while (current != nullptr) { count++; current = current->next; }
        file << count << " ";
        current = db.forwardLists[i].node;
        while (current != nullptr) { file << current->key << " "; current = current->next; }
        file << endl;
    }

    file << "DOUBLE_LISTS " << db.doubleListCount << endl;
    for (int i = 0; i < db.doubleListCount; i++) {
        file << db.doubleLists[i].name << " ";
        DNode* current = db.doubleLists[i].head;
        int count = 0;
        while (current != nullptr) { count++; current = current->next; }
        file << count << " ";
        current = db.doubleLists[i].head;
        while (current != nullptr) { file << current->key << " "; current = current->next; }
        file << endl;
    }

    file << "STACKS " << db.stackCount << endl;
    for (int i = 0; i < db.stackCount; i++) {
        file << db.stacks[i].name << " ";
        Node* current = db.stacks[i].head;
        int count = 0;
        while (current != nullptr) { count++; current = current->next; }
        file << count << " ";
        current = db.stacks[i].head;
        while (current != nullptr) { file << current->key << " "; current = current->next; }
        file << endl;
    }

    file << "QUEUES " << db.queueCount << endl;
    for (int i = 0; i < db.queueCount; i++) {
        file << db.queues[i].name << " ";
        Node* current = db.queues[i].front;
        int count = 0;
        while (current != nullptr) { count++; current = current->next; }
        file << count << " ";
        current = db.queues[i].front;
        while (current != nullptr) { file << current->key << " "; current = current->next; }
        file << endl;
    }

    file << "TREES " << db.treeCount << endl;
    for (int i = 0; i < db.treeCount; i++) {
        file << db.trees[i].name << " ";
        int count = 0;
        countNodes(&db.trees[i], db.trees[i].root, count);
        file << count << " ";
        saveNodes(&db.trees[i], db.trees[i].root, file);
        file << endl;
    }
    file.close();
}

void LoadDatabaseFromFile(Database& db, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Файл не найден, будет создан новый: " << filename << endl;
        return;
    }

    for (int i = 0; i < db.arrayCount; i++) destroyArray(db.arrays[i]);
    InitDatabase(db);

    string section;
    int count;
    while (file >> section) {
        if (section == "ARRAYS") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name; int size; file >> name >> size;
                if (db.arrayCount < MAX_STRUCTURES) {
                    strcpy(db.arrays[db.arrayCount].name, name.c_str());
                    createArray(db.arrays[db.arrayCount]);
                    for (int j = 0; j < size; j++) { string val; file >> val; addToEnd(db.arrays[db.arrayCount], val); }
                    db.arrayCount++;
                }
            }
        }
        else if (section == "FORWARD_LISTS") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name; int size; file >> name >> size;
                if (db.forwardListCount < MAX_STRUCTURES && size > 0) {
                    strcpy(db.forwardLists[db.forwardListCount].name, name.c_str());
                    string first; file >> first;
                    CreateFL(db.forwardLists[db.forwardListCount], first);
                    for (int j = 1; j < size; j++) { string val; file >> val; AdddToEnd(db.forwardLists[db.forwardListCount], val); }
                    db.forwardListCount++;
                }
            }
        }
        else if (section == "DOUBLE_LISTS") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name; int size; file >> name >> size;
                if (db.doubleListCount < MAX_STRUCTURES && size > 0) {
                    strcpy(db.doubleLists[db.doubleListCount].name, name.c_str());
                    string first; file >> first;
                    CreateDL(db.doubleLists[db.doubleListCount], first);
                    for (int j = 1; j < size; j++) { string val; file >> val; AddToEnd(db.doubleLists[db.doubleListCount], val); }
                    db.doubleListCount++;
                }
            }
        }
        else if (section == "STACKS") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name; int size; file >> name >> size;
                if (db.stackCount < MAX_STRUCTURES) {
                    strcpy(db.stacks[db.stackCount].name, name.c_str());
                    CreateStack(&db.stacks[db.stackCount]);
                    for (int j = 0; j < size; j++) { string val; file >> val; push(&db.stacks[db.stackCount], val); }
                    db.stackCount++;
                }
            }
        }
        else if (section == "QUEUES") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name; int size; file >> name >> size;
                if (db.queueCount < MAX_STRUCTURES) {
                    strcpy(db.queues[db.queueCount].name, name.c_str());
                    CreateQueue(&db.queues[db.queueCount]);
                    for (int j = 0; j < size; j++) { string val; file >> val; QPush(&db.queues[db.queueCount], val); }
                    db.queueCount++;
                }
            }
        }
        else if (section == "TREES") {
            file >> count;
            for (int i = 0; i < count; i++) {
                string name; int size; file >> name >> size;
                if (db.treeCount < MAX_STRUCTURES) {
                    strcpy(db.trees[db.treeCount].name, name.c_str());
                    CreateTree(&db.trees[db.treeCount]);
                    for (int j = 0; j < size; j++) { int val; file >> val; insert(&db.trees[db.treeCount], val); }
                    db.treeCount++;
                }
            }
        }
    }
    file.close();
}

void ProcessCommand(Database& db, const string& command) {
    istringstream iss(command);
    string cmd, structName, value, targetValue;
    int index;
    iss >> cmd;

    if (cmd == "MPUSHTOEND") {
        iss >> structName >> value;
        DynamicArray* arr = FindArray(db, structName.c_str());
        if (!arr && db.arrayCount < MAX_STRUCTURES) {
            strcpy(db.arrays[db.arrayCount].name, structName.c_str());
            createArray(db.arrays[db.arrayCount]);
            arr = &db.arrays[db.arrayCount];
            db.arrayCount++;
            cout << "Создан новый массив: " << structName << endl;
        }
        if (arr) { addToEnd(*arr, value); cout << value << endl; }
    }
    else if (cmd == "MPUSHTOINDEX") {
        iss >> structName >> index >> value;
        DynamicArray* arr = FindArray(db, structName.c_str());
        if (arr) { addAtIndex(*arr, index, value); cout << value << endl; }
    }
    else if (cmd == "MGET") {
        iss >> structName >> index;
        DynamicArray* arr = FindArray(db, structName.c_str());
        if (arr) cout << getElement(*arr, index) << endl;
    }
    else if (cmd == "MDEL") {
        iss >> structName >> index;
        DynamicArray* arr = FindArray(db, structName.c_str());
        if (arr) { 
            removeAtIndex(*arr, index); 
            cout << "Удален элемент по индексу " << index << " из массива " << structName << endl; 
        }
    }
    else if (cmd == "MSET") {
        iss >> structName >> index >> value;
        DynamicArray* arr = FindArray(db, structName.c_str());
        if (arr) { 
            setElement(*arr, index, value); 
            cout << "Заменен элемент по индексу " << index << " в массиве " << structName << endl; 
        }
    }
    else if (cmd == "MLENGTH") {
        iss >> structName;
        DynamicArray* arr = FindArray(db, structName.c_str());
        if (arr) cout << getLength(*arr) << endl;
    }
    else if (cmd == "FPUSHHEAD") {
        iss >> structName >> value;
        ForwardList* list = FindForwardList(db, structName.c_str());
        if (!list && db.forwardListCount < MAX_STRUCTURES) {
            strcpy(db.forwardLists[db.forwardListCount].name, structName.c_str());
            CreateFL(db.forwardLists[db.forwardListCount], value);
            list = &db.forwardLists[db.forwardListCount];
            db.forwardListCount++;
            cout << "Создан новый односвязный список: " << structName << endl;
        } else if (list) {
            AdddToBeginning(*list, value);
        }
        if (list) cout << value << endl;
    }
    else if (cmd == "FPUSHTAIL") {
        iss >> structName >> value;
        ForwardList* list = FindForwardList(db, structName.c_str());
        if (!list && db.forwardListCount < MAX_STRUCTURES) {
            strcpy(db.forwardLists[db.forwardListCount].name, structName.c_str());
            CreateFL(db.forwardLists[db.forwardListCount], value);
            list = &db.forwardLists[db.forwardListCount];
            db.forwardListCount++;
            cout << "Создан новый односвязный список: " << structName << endl;
        } else if (list) {
            AdddToEnd(*list, value);
        }
        if (list) cout << value << endl;
    }
    else if (cmd == "FDELVALUE") {
        iss >> structName >> value;
        ForwardList* list = FindForwardList(db, structName.c_str());
        if (list && DdeleteByValue(*list, value)) cout << "Удален элемент " << value << endl;
    }
    else if (cmd == "FFIND") {
        iss >> structName >> value;
        ForwardList* list = FindForwardList(db, structName.c_str());
        if (list) cout << (FinddNodeByValue(*list, value) ? "TRUE" : "FALSE") << endl;
    }
    else if (cmd == "FGET") {
        iss >> structName;
        ForwardList* list = FindForwardList(db, structName.c_str());
        if (list) cout << FGet(*list) << endl;
    }
    else if (cmd == "LPUSHHEAD") {
        iss >> structName >> value;
        DoubleList* list = FindDoubleList(db, structName.c_str());
        if (!list && db.doubleListCount < MAX_STRUCTURES) {
            strcpy(db.doubleLists[db.doubleListCount].name, structName.c_str());
            CreateDL(db.doubleLists[db.doubleListCount], value);
            list = &db.doubleLists[db.doubleListCount];
            db.doubleListCount++;
            cout << "Создан новый двусвязный список: " << structName << endl;
        } else if (list) {
            AddToBeginning(*list, value);
        }
        if (list) cout << value << endl;
    }
    else if (cmd == "LPUSHTAIL") {
        iss >> structName >> value;
        DoubleList* list = FindDoubleList(db, structName.c_str());
        if (!list && db.doubleListCount < MAX_STRUCTURES) {
            strcpy(db.doubleLists[db.doubleListCount].name, structName.c_str());
            CreateDL(db.doubleLists[db.doubleListCount], value);
            list = &db.doubleLists[db.doubleListCount];
            db.doubleListCount++;
            cout << "Создан новый двусвязный список: " << structName << endl;
        } else if (list) {
            AddToEnd(*list, value);
        }
        if (list) cout << value << endl;
    }
    else if (cmd == "LGET") {
        iss >> structName;
        DoubleList* list = FindDoubleList(db, structName.c_str());
        if (list) cout << LGet(*list) << endl;
    }
    else if (cmd == "SPUSH") {
        iss >> structName >> value;
        Stack* stack = FindStack(db, structName.c_str());
        if (!stack && db.stackCount < MAX_STRUCTURES) {
            strcpy(db.stacks[db.stackCount].name, structName.c_str());
            CreateStack(&db.stacks[db.stackCount]);
            stack = &db.stacks[db.stackCount];
            db.stackCount++;
            cout << "Создан новый стек: " << structName << endl;
        }
        if (stack) { push(stack, value); cout << value << endl; }
    }
    else if (cmd == "SPOP") {
        iss >> structName;
        Stack* stack = FindStack(db, structName.c_str());
        if (stack) cout << pop(stack) << endl;
    }
    else if (cmd == "SGET") {
        iss >> structName;
        Stack* stack = FindStack(db, structName.c_str());
        if (stack) cout << SGet(stack) << endl;
    }
    else if (cmd == "QPUSH") {
        iss >> structName >> value;
        Queue* queue = FindQueue(db, structName.c_str());
        if (!queue && db.queueCount < MAX_STRUCTURES) {
            strcpy(db.queues[db.queueCount].name, structName.c_str());
            CreateQueue(&db.queues[db.queueCount]);
            queue = &db.queues[db.queueCount];
            db.queueCount++;
            cout << "Создана новая очередь: " << structName << endl;
        }
        if (queue) { QPush(queue, value); cout << value << endl; }
    }
    else if (cmd == "QPOP") {
        iss >> structName;
        Queue* queue = FindQueue(db, structName.c_str());
        if (queue) cout << QPop(queue) << endl;
    }
    else if (cmd == "QGET") {
        iss >> structName;
        Queue* queue = FindQueue(db, structName.c_str());
        if (queue) cout << QGet(queue) << endl;
    }
    else if (cmd == "TINSERT") {
        iss >> structName >> value;
        AVLTree* tree = FindTree(db, structName.c_str());
        if (!tree && db.treeCount < MAX_STRUCTURES) {
            strcpy(db.trees[db.treeCount].name, structName.c_str());
            CreateTree(&db.trees[db.treeCount]);
            tree = &db.trees[db.treeCount];
            db.treeCount++;
            cout << "Создано новое АВЛ-дерево: " << structName << endl;
        }
        if (tree) { insert(tree, stoi(value)); cout << value << endl; }
    }
    else if (cmd == "TDELETE") {
        iss >> structName >> value;
        AVLTree* tree = FindTree(db, structName.c_str());
        if (tree) {
            if (remove(tree, stoi(value))) cout << "Удален элемент " << value << " из АВЛ-дерева " << structName << endl;
            else cout << "Элемент не найден" << endl;
        }
    }
    else if (cmd == "TSEARCH") {
        iss >> structName >> value;
        AVLTree* tree = FindTree(db, structName.c_str());
        if (tree) cout << (search(tree, stoi(value)) ? "TRUE" : "FALSE") << endl;
    }
    else if (cmd == "PRINT") {
        cout << "=== ТЕКУЩЕЕ СОСТОЯНИЕ СТРУКТУР ===" << endl;
        for (int i = 0; i < db.arrayCount; i++) printArray(db.arrays[i]);
        for (int i = 0; i < db.forwardListCount; i++) PrinttList(db.forwardLists[i]);
        for (int i = 0; i < db.doubleListCount; i++) PrintList(db.doubleLists[i]);
        for (int i = 0; i < db.stackCount; i++) printStack(&db.stacks[i]);
        for (int i = 0; i < db.queueCount; i++) printQueue(&db.queues[i]);
        for (int i = 0; i < db.treeCount; i++) printTree(&db.trees[i]);
    }
    else {
        cout << "Неизвестная команда: " << cmd << endl;
    }
}

void DestroyDatabase(Database& db) {
    for (int i = 0; i < db.arrayCount; i++) destroyArray(db.arrays[i]);
    for (int i = 0; i < db.forwardListCount; i++) DestroyForwardList(db.forwardLists[i]);
    for (int i = 0; i < db.doubleListCount; i++) DestroyDoubleList(db.doubleLists[i]);
    for (int i = 0; i < db.stackCount; i++) DestroyStack(&db.stacks[i]);
    for (int i = 0; i < db.queueCount; i++) DestroyQueue(&db.queues[i]);
    for (int i = 0; i < db.treeCount; i++) destroyTree(&db.trees[i]);
    InitDatabase(db);
}

