#pragma once

#include <iostream>
#include <string>
#include "Models.h"
using namespace std;

enum SlotState
{
    EMPTY,
    OCCUPIED,
    DELETED
};

struct HashSlot
{
    Parcel *data;
    SlotState state;

    HashSlot();
};

class HashTable
{
private:
    HashSlot *table;
    int capacity;
    int count;
    int deletedCount;

    int hashFunction(const string &key) const;
    void rehash(int newCapacity);

public:
    HashTable();
    ~HashTable();

    bool insert(Parcel *p);
    Parcel *search(const string &id) const;
    bool remove(const string &id);
    void clear();

    int Size() const;
    int Capacity() const;
    bool isEmpty() const;
    float loadFactor() const;
    void display() const;
};