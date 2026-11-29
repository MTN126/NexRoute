#pragma once

#include <iostream>
using namespace std;

template <typename T>
struct Node
{
    T data;
    Node<T> *NextPtr;

    Node();
    Node(T data);
};

template <typename T>
class LinkedList
{
private:
    Node<T> *head;
    Node<T> *tail;
    int size;

public:
    LinkedList();
    
    void push_front(T val);
    void push_back(T val);
    void insertAt(int pos, T val);
    
    void pop_front();
    void pop_back();
    void deleteAt(int pos);
    void clear();
    
    T at(int index) const;
    void update(int pos, T val);
    int search(T key) const;
    
    void reverse();
    bool isEmpty() const;
    int Size() const;
    void display() const;
    
    ~LinkedList();
};

#include "LinkedList.cpp"