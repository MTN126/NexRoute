#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include "Models.h"
#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "Heap.h"
#include "DoublyLinkedList.h"
#include "BST.h"
#include "AVL.h"
#include "Graph.h"
#include "HashTable.h"

using namespace std;

class RouteWise
{
private:
    LinkedList<Customer *> customers;
    LinkedList<Parcel *> parcels;
    Queue<Parcel *> normalQueue;
    Heap<Parcel *> urgentHeap;
    Stack<Operation> undoStack;
    DoublyLinkedList<Parcel *> history;
    BST bstIndex;
    AVLTree avlIndex;
    HashTable hashIndex;
    int arrivalCounter;
    Graph demoNetwork;

    Customer *findCustomer(const string &id) const;
    static bool higherPriority(Parcel *a, Parcel *b);
    
    public:
    RouteWise();
    ~RouteWise();
    
    void registerCustomer();
    void registerParcel();
    void searchParcel();
    void addNormalRequest();
    void displayParcels();
    void compareTrees();
    
    void addUrgentRequest();
    void processNext();
    void markDelivered();
    void undoLast();
    void displayPending();
    void showStats();
    void showMenu();
    void displayHash();
    
    void buildDemoGraph();
    void displayNetwork();
    void exploreBFS();
    void exploreDFS();
    void findShortestRoute();
    void planMST();

    void loadData();
};