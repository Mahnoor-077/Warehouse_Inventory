#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>

using namespace std;

template <typename T>
struct QueueNode {
    T data;
    QueueNode<T>* next;

    QueueNode(T d) : data(d), next(nullptr) {}
};

template <typename T>
class Queue {
private:
    QueueNode<T>* front;
    QueueNode<T>* rear;
    int count;

public:
    Queue() : front(nullptr), rear(nullptr), count(0) {}

    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    void enqueue(T val) {
        QueueNode<T>* newNode = new QueueNode<T>(val);
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
    }

    T dequeue() {
        if (front == nullptr) return nullptr;
        QueueNode<T>* temp = front;
        T val = temp->data;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        count--;
        return val;
    }

    T peek() const {
        if (front == nullptr) return nullptr;
        return front->data;
    }

    bool isEmpty() const {
        return front == nullptr;
    }

    int getSize() const {
        return count;
    }

    void displayQueue() const {
        QueueNode<T>* current = front;
        if (!current) {
            cout << "  (Empty FIFO Queue)" << endl;
            return;
        }
        while (current != nullptr) {
            current->data->displayBatch();
            current = current->next;
        }
    }
};

#endif