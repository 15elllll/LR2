#include "tree.h"
#include <algorithm>

void CreateTree(AVLTree* tree) {
    tree->root = nullptr;
}

int height(TNode* N) {
    if (N == nullptr) return 0;
    return N->height;
}

int getBalance(TNode* N) {
    if (N == nullptr) return 0;
    return height(N->left) - height(N->right);
}

TNode* rightRotate(TNode* y) {
    TNode* x = y->left;
    TNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

TNode* leftRotate(TNode* x) {
    TNode* y = x->right;
    TNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

TNode* insertNode(TNode* node, int key) {
    if (node == nullptr) {
        return new TNode{ key, 1, nullptr, nullptr };
    }

    if (key < node->key) {
        node->left = insertNode(node->left, key);
    } else if (key > node->key) {
        node->right = insertNode(node->right, key);
    } else {
        return node; // Дубликаты ключей не допускаются
    }

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    // Левый-Левый случай (LL)
    if (balance > 1 && key < node->left->key) return rightRotate(node);

    // Правый-Правый случай (RR)
    if (balance < -1 && key > node->right->key) return leftRotate(node);

    // Левый-Правый случай (LR)
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Правый-Левый случай (RL)
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void insert(AVLTree* tree, int key) {
    tree->root = insertNode(tree->root, key);
}

TNode* minValueNode(TNode* node) {
    TNode* current = node;
    while (current->left != nullptr) current = current->left;
    return current;
}

TNode* deleteNode(TNode* root, int key) {
    if (root == nullptr) return root;

    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        if ((root->left == nullptr) || (root->right == nullptr)) {
            TNode* temp = root->left ? root->left : root->right;
            if (temp == nullptr) {
                temp = root;
                root = nullptr;
            } else {
                *root = *temp;
            }
            delete temp;
        } else {
            TNode* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
    }

    if (root == nullptr) return root;

    root->height = 1 + max(height(root->left), height(root->right));
    int balance = getBalance(root);

    // Левый-Левый случай (LL)
    if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);

    // Левый-Правый случай (LR)
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Правый-Правый случай (RR)
    if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);

    // Правый-Левый случай (RL)
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

bool remove(AVLTree* tree, int key) {
    if (!search(tree, key)) return false;
    tree->root = deleteNode(tree->root, key);
    return true;
}

TNode* searchNode(TNode* root, int key) {
    if (root == nullptr || root->key == key) return root;
    if (key < root->key) return searchNode(root->left, key);
    return searchNode(root->right, key);
}

bool search(AVLTree* tree, int key) {
    return searchNode(tree->root, key) != nullptr;
}

void inOrderTraversal(TNode* root) {
    if (root != nullptr) {
        inOrderTraversal(root->left);
        cout << root->key << " ";
        inOrderTraversal(root->right);
    }
}

void printTree(AVLTree* tree) {
    if (tree->root == nullptr) {
        cout << "АВЛ-дерево " << tree->name << " пустое" << endl;
        return;
    }
    cout << "АВЛ-дерево " << tree->name << ": ";
    inOrderTraversal(tree->root);
    cout << endl;
}

void freeTree(TNode* node) {
    if (node != nullptr) {
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }
}

void destroyTree(AVLTree* tree) {
    freeTree(tree->root);
    tree->root = nullptr;
}

