#ifndef AVLTREE_H
#define AVLTREE_H

#include <iostream>
#include <string>
using namespace std;

struct TNode {
    int key;
    int height; // Высота узла для контроля баланса
    TNode* left;
    TNode* right;
};

struct AVLTree {
    TNode* root = nullptr;
    char name[20];
};

void CreateTree(AVLTree* tree);
int height(TNode* N);
int getBalance(TNode* N);
TNode* rightRotate(TNode* y);
TNode* leftRotate(TNode* x);
TNode* insertNode(TNode* node, int key);
void insert(AVLTree* tree, int key);
TNode* minValueNode(TNode* node);
TNode* deleteNode(TNode* root, int key);
bool remove(AVLTree* tree, int key);
TNode* searchNode(TNode* root, int key);
bool search(AVLTree* tree, int key);
void inOrderTraversal(TNode* root);
void printTree(AVLTree* tree);
void freeTree(TNode* node);
void destroyTree(AVLTree* tree);

#endif

