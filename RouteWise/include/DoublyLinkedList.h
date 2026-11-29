#pragma once

#include <iostream>
using namespace std;

template <typename T>
struct DNode
{
    T data;
    DNode<T> *NextPtr;
    DNode<T> *PrevPtr;

    DNode(T val);
};

template <typename T>
class DoublyLinkedList
{
private:
    DNode<T> *head;
    DNode<T> *tail;
    int size;

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    void append(T val);
    void removeLast();
    bool remove(T val);
    T at(int index) const;
    bool isEmpty() const;
    int Size() const;
    void clear();
    void displayForward() const;
    void displayBackward() const;
};

#include "DoublyLinkedList.cpp"
