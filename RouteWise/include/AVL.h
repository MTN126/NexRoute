#pragma once

#include <iostream>
#include <string>
#include <algorithm>
#include "Models.h"
using namespace std;

struct AVLTreeNode
{
    Parcel *data;
    AVLTreeNode *left;
    AVLTreeNode *right;
    int height;

    AVLTreeNode(Parcel *p);
};

class AVLTree
{
private:
    AVLTreeNode *root;
    int size;

    int height(AVLTreeNode *node) const;
    void updateHeight(AVLTreeNode *node);
    int getBalance(AVLTreeNode *node) const;
    AVLTreeNode *rotateRight(AVLTreeNode *node);
    AVLTreeNode *rotateLeft(AVLTreeNode *node);

    AVLTreeNode *insert(AVLTreeNode *node, Parcel *val);
    AVLTreeNode *remove(AVLTreeNode *node, const string &id);
    Parcel *search(AVLTreeNode *node, const string &id) const;
    void inOrder(AVLTreeNode *node) const;
    void preOrder(AVLTreeNode *node) const;
    void postOrder(AVLTreeNode *node) const;
    void destroy(AVLTreeNode *node);

public:
    AVLTree();
    
    bool insert(Parcel *val);
    void remove(const string &id);
    void clear();
    
    Parcel *search(const string &id) const;
    
    void inOrder() const;
    void preOrder() const;
    void postOrder() const;
    
    int height() const;
    int Size() const;
    bool isEmpty() const;
    
    ~AVLTree();
};