#ifndef AVLTREE_H
#define AVLTREE_H

#include <string>

using namespace std;

template <typename T>
struct AVLNode {
    string key;
    T data;
    AVLNode<T>* left;
    AVLNode<T>* right;
    int height;

    AVLNode(const string& k, T d) : key(k), data(d), left(nullptr), right(nullptr), height(1) {}
};

template <typename T>
class AVLTree {
private:
    AVLNode<T>* root;
    int nodeCount;

    int getHeight(AVLNode<T>* node) const {
        return node ? node->height : 0;
    }

    int getBalance(AVLNode<T>* node) const {
        return node ? (getHeight(node->left) - getHeight(node->right)) : 0;
    }

    int maxVal(int a, int b) const {
        return (a > b) ? a : b;
    }

    AVLNode<T>* rotateRight(AVLNode<T>* y) {
        AVLNode<T>* x = y->left;
        AVLNode<T>* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = maxVal(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = maxVal(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    AVLNode<T>* rotateLeft(AVLNode<T>* x) {
        AVLNode<T>* y = x->right;
        AVLNode<T>* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = maxVal(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = maxVal(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    AVLNode<T>* insertNode(AVLNode<T>* node, const string& key, T val, bool& inserted) {
        if (!node) {
            inserted = true;
            nodeCount++;
            return new AVLNode<T>(key, val);
        }

        if (key < node->key) {
            node->left = insertNode(node->left, key, val, inserted);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key, val, inserted);
        } else {
            inserted = false;
            return node;
        }

        node->height = 1 + maxVal(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && key < node->left->key) {
            return rotateRight(node);
        }
        if (balance < -1 && key > node->right->key) {
            return rotateLeft(node);
        }
        if (balance > 1 && key > node->left->key) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && key < node->right->key) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    AVLNode<T>* minValueNode(AVLNode<T>* node) const {
        AVLNode<T>* current = node;
        while (current && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    AVLNode<T>* removeNode(AVLNode<T>* node, const string& key, bool& removed) {
        if (!node) return nullptr;

        if (key < node->key) {
            node->left = removeNode(node->left, key, removed);
        } else if (key > node->key) {
            node->right = removeNode(node->right, key, removed);
        } else {
            removed = true;
            if (!node->left || !node->right) {
                AVLNode<T>* temp = node->left ? node->left : node->right;
                if (!temp) {
                    delete node;
                    nodeCount--;
                    return nullptr;
                } else {
                    *node = *temp;
                    delete temp;
                    nodeCount--;
                }
            } else {
                AVLNode<T>* temp = minValueNode(node->right);
                node->key = temp->key;
                node->data = temp->data;
                bool dummy = false;
                node->right = removeNode(node->right, temp->key, dummy);
            }
        }

        if (!node) return nullptr;

        node->height = 1 + maxVal(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0) {
            return rotateRight(node);
        }
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && getBalance(node->right) <= 0) {
            return rotateLeft(node);
        }
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    void inOrderHelper(AVLNode<T>* node, T* arr, int& index) const {
        if (!node) return;
        inOrderHelper(node->left, arr, index);
        arr[index++] = node->data;
        inOrderHelper(node->right, arr, index);
    }

    void destroyTree(AVLNode<T>* node) {
        if (!node) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr), nodeCount(0) {}

    ~AVLTree() {
        clear();
    }

    bool insert(const string& key, T val) {
        bool inserted = false;
        root = insertNode(root, key, val, inserted);
        return inserted;
    }

    T search(const string& key) const {
        AVLNode<T>* current = root;
        while (current != nullptr) {
            if (key == current->key) {
                return current->data;
            } else if (key < current->key) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        return nullptr;
    }

    bool remove(const string& key) {
        bool removed = false;
        root = removeNode(root, key, removed);
        return removed;
    }

    int inOrderCollect(T* arr) const {
        int index = 0;
        inOrderHelper(root, arr, index);
        return index;
    }

    int getSize() const {
        return nodeCount;
    }

    bool isEmpty() const {
        return nodeCount == 0;
    }

    void clear() {
        destroyTree(root);
        root = nullptr;
        nodeCount = 0;
    }
};

#endif