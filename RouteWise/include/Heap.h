#pragma once

#include <iostream>
using namespace std;

template <typename T>
class Heap
{
private:
    T *arr;
    int size;
    int capacity;
    bool (*higher)(T a, T b);

    void siftUp(int i);
    void siftDown(int i);
    void grow();

public:
    Heap(bool (*cmp)(T a, T b));
    ~Heap();

    void insert(T val);
    T extract();
    T peek() const;
    bool isEmpty() const;
    int Size() const;
    void clear();
};

#include "Heap.cpp"
