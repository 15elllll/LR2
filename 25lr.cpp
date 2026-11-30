// * вариант
#include <iostream>
#include <string>
#include "lr1/array.h"

using namespace std;

struct HuffNode {
    char ch;
    int freq;
    HuffNode* left;
    HuffNode* right;
    HuffNode(char c, int f, HuffNode* l = nullptr, HuffNode* r = nullptr)
        : ch(c), freq(f), left(l), right(r) {}
};

struct QNode {
    HuffNode* treeNode;
    QNode* next;
};

struct NodeQueue {
    QNode* front = nullptr;
    QNode* rear = nullptr;
    int count = 0;

    void push(HuffNode* node) {
        QNode* newNode = new QNode{node, nullptr};
        if (!rear) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
    }

    HuffNode* popMin() {
        if (!front) return nullptr;
        QNode* minPrev = nullptr;
        QNode* minNode = front;
        QNode* prev = front;
        QNode* curr = front->next;

        while (curr) {
            if (curr->treeNode->freq < minNode->treeNode->freq) {
                minNode = curr;
                minPrev = prev;
            }
            prev = curr;
            curr = curr->next;
        }

        if (!minPrev) front = minNode->next;
        else minPrev->next = minNode->next;

        if (minNode == rear) rear = minPrev;

        HuffNode* res = minNode->treeNode;
        delete minNode;
        count--;
        return res;
    }

    int size() const { return count; }

    ~NodeQueue() {
        while (front) {
            QNode* tmp = front;
            front = front->next;
            delete tmp;
        }
    }
};

class HuffmanCoder {
private:
    HuffNode* root = nullptr;
    DynamicArray codes;
    DynamicArray uniqueChars;

    void generateCodes(HuffNode* node, const string& prefix) {
        if (!node) return;
        if (!node->left && !node->right) {
            int idx = static_cast<unsigned char>(node->ch);
            setElement(codes, idx, prefix.empty() ? "0" : prefix);
            return;
        }
        generateCodes(node->left, prefix + "0");
        generateCodes(node->right, prefix + "1");
    }

    void freeTree(HuffNode* node) {
        if (!node) return;
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }

public:
    HuffmanCoder() {
        createArray(codes, 256);
        for (int i = 0; i < 256; i++) {
            addToEnd(codes, "");
        }
        createArray(uniqueChars, 32);
    }

    HuffmanCoder(const HuffmanCoder&) = delete;
    HuffmanCoder& operator=(const HuffmanCoder&) = delete;

    ~HuffmanCoder() {
        freeTree(root);
        destroyArray(codes);
        destroyArray(uniqueChars);
    }

    void build(const string& text) {
        freeTree(root);
        root = nullptr;
        for (int i = 0; i < 256; i++) {
            setElement(codes, i, "");
        }
        destroyArray(uniqueChars);
        createArray(uniqueChars, 32);

        int freq[256] = {0};
        for (unsigned char c : text) {
            freq[c]++;
        }

        NodeQueue q;
        for (int i = 0; i < 256; i++) {
            if (freq[i] > 0) {
                char ch = static_cast<char>(i);
                addToEnd(uniqueChars, string(1, ch));
                q.push(new HuffNode(ch, freq[i]));
            }
        }

        while (q.size() > 1) {
            HuffNode* left = q.popMin();
            HuffNode* right = q.popMin();
            q.push(new HuffNode('\0', left->freq + right->freq, left, right));
        }

        if (q.size() == 1) {
            root = q.popMin();
            generateCodes(root, "");
        }
    }

    string encode(const string& text) const {
        string res;
        for (unsigned char c : text) {
            res += getElement(codes, c);
        }
        return res;
    }

    string decode(const string& bits) const {
        if (!root) return "";
        string res;

        if (!root->left && !root->right) {
            for (char b : bits) {
                if (b == '0') res += root->ch;
            }
            return res;
        }

        HuffNode* curr = root;
        for (char b : bits) {
            if (b != '0' && b != '1') continue;
            curr = (b == '0') ? curr->left : curr->right;
            if (!curr) return "";
            if (!curr->left && !curr->right) {
                res += curr->ch;
                curr = root;
            }
        }
        return res;
    }

    void printTable() const {
        cout << "Таблица кодов:\n";
        int len = getLength(uniqueChars);
        for (int i = 0; i < len; i++) {
            string chStr = getElement(uniqueChars, i);
            unsigned char idx = static_cast<unsigned char>(chStr[0]);
            cout << " '" << chStr << "' : " << getElement(codes, idx) << "\n";
        }
    }
};

int main() {
    setlocale(LC_ALL, "");
    string text;
    cout << "Введите строку для кодирования: ";
    getline(cin, text);

    if (text.empty()) {
        cout << "Строка пуста.\n";
        return 0;
    }

    HuffmanCoder coder;
    coder.build(text);

    string encoded = coder.encode(text);
    cout << "Закодировано: " << encoded << endl;
    coder.printTable();
    cout << "Декодировано: " << coder.decode(encoded) << endl;

    return 0;
}