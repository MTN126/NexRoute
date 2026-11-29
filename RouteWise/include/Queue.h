#pragma once

#include <iostream>
using namespace std;

template <typename T>
struct QueueNode
{
    T data;
    QueueNode<T> *next;

    QueueNode(T val);
};

template <typename T>
class Queue
{
private:
    QueueNode<T> *front;
    QueueNode<T> *rear;
    int size;

public:
    Queue();
    void enqueue(T val);
    void enqueueFront(T val);
    T dequeue();
    T Front() const;
    T at(int index);
    bool isEmpty() const;
    int Size() const;
    void display() const;
    void clear();
    ~Queue();
};

#include "Queue.cpp"