#pragma once

#include <iostream>
#include <string>
#include <algorithm>
#include "Models.h"
using namespace std;

struct TreeNode
{
    Parcel *data;
    TreeNode *left;
    TreeNode *right;

    TreeNode(Parcel *p);
};

class BST
{
private:
    TreeNode *root;
    int size;

    TreeNode *insert(TreeNode *node, Parcel *val);
    TreeNode *remove(TreeNode *node, const string &id);
    Parcel *search(TreeNode *node, const string &id) const;
    int height(TreeNode *node) const;
    void inOrder(TreeNode *node) const;
    void preOrder(TreeNode *node) const;
    void postOrder(TreeNode *node) const;
    void destroy(TreeNode *node);

public:
    BST();
    
    bool insert(Parcel *p);
    void remove(const string &id);
    void clear();
    
    Parcel *search(const string &id) const;
    
    void inOrder() const;
    void preOrder() const;
    void postOrder() const;
    
    int height() const;
    int Size() const;
    bool isEmpty() const;
    
    ~BST();
};