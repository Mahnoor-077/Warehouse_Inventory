#ifndef STACK_H
#define STACK_H

#include <iostream>

using namespace std;

template <typename T>
struct StackNode {
    T data;
    StackNode<T>* next;

    StackNode(T d) : data(d), next(nullptr) {}
};

template <typename T>
class Stack {
private:
    StackNode<T>* top;
    int count;

public:
    Stack() : top(nullptr), count(0) {}

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(T val) {
        StackNode<T>* newNode = new StackNode<T>(val);
        newNode->next = top;
        top = newNode;
        count++;
    }

    T pop() {
        if (top == nullptr) return nullptr;
        StackNode<T>* temp = top;
        T val = temp->data;
        top = top->next;
        delete temp;
        count--;
        return val;
    }

    T peek() const {
        if (top == nullptr) return nullptr;
        return top->data;
    }

    bool isEmpty() const {
        return top == nullptr;
    }

    int getSize() const {
        return count;
    }

    void displayStack() const {
        StackNode<T>* current = top;
        if (!current) {
            cout << "  (Empty LIFO Stack)" << endl;
            return;
        }
        while (current != nullptr) {
            current->data->displayBatch();
            current = current->next;
        }
    }
};

#endif