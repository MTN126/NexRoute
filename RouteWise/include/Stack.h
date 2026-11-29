#pragma once

#include <iostream>
using namespace std;

template <typename T>
struct StackNode
{
    T data;
    StackNode<T> *NextPtr;

    StackNode(T val);
};

template <typename T>
class Stack
{
private:
    StackNode<T> *top;
    int size;

public:
    Stack();
    ~Stack();

    void push(T val);
    T pop();
    T peek() const;
    bool isEmpty() const;
    int Size() const;
    void clear();
};

#include "Stack.cpp"
