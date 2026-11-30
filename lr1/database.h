#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include "array.h"
#include "ForwardList.h"
#include "DoubleList.h"
#include "stack.h"
#include "queue.h"
#include "tree.h"

using namespace std;

const int MAX_STRUCTURES = 100;

struct Database {
    DynamicArray arrays[MAX_STRUCTURES];
    ForwardList forwardLists[MAX_STRUCTURES];
    DoubleList doubleLists[MAX_STRUCTURES];
    Stack stacks[MAX_STRUCTURES];
    Queue queues[MAX_STRUCTURES];
    AVLTree trees[MAX_STRUCTURES]; // Переключено на АВЛ-деревья
    int arrayCount;
    int forwardListCount;
    int doubleListCount;
    int stackCount;
    int queueCount;
    int treeCount;
};

void InitDatabase(Database& db);
void DestroyDatabase(Database& db);
void ProcessCommand(Database& db, const string& command);
void SaveDatabaseToFile(const Database& db, const string& filename);
void LoadDatabaseFromFile(Database& db, const string& filename);
void countNodes(const AVLTree* tree, TNode* node, int& count);
void saveNodes(const AVLTree* tree, TNode* node, ofstream& file);

#endif

