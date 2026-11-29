#include "AVL.h"
#include <iomanip>

AVLTreeNode::AVLTreeNode(Parcel *p)
{
    this->data = p;
    left = right = nullptr;
    height = 1;
}

AVLTree::AVLTree()
{
    root = nullptr;
    size = 0;
}

bool AVLTree::isEmpty() const
{
    return (root == nullptr);
}

int AVLTree::height(AVLTreeNode *node) const
{
    if (node == nullptr)
    {
        return 0;
    }
    return node->height;
}

void AVLTree::updateHeight(AVLTreeNode *node)
{
    node->height = 1 + max(height(node->left), height(node->right));
}

int AVLTree::getBalance(AVLTreeNode *node) const
{
    if (node == nullptr)
    {
        return 0;
    }
    return (height(node->left) - height(node->right));
}

AVLTreeNode *AVLTree::rotateRight(AVLTreeNode *node)
{
    AVLTreeNode *y = node->left;
    AVLTreeNode *subtree = y->right;
    y->right = node;
    node->left = subtree;
    updateHeight(node);
    updateHeight(y);
    return y;
}

AVLTreeNode *AVLTree::rotateLeft(AVLTreeNode *node)
{
    AVLTreeNode *y = node->right;
    AVLTreeNode *subtree = y->left;
    y->left = node;
    node->right = subtree;
    updateHeight(node);
    updateHeight(y);
    return y;
}

bool AVLTree::insert(Parcel *val)
{
    if (val == nullptr)
    {
        cout << "Error: Cannot insert a null parcel.\n";
        return false;
    }

    if (search(val->TrackingID) != nullptr)
    {
        cout << "Error: A parcel with tracking ID " << val->TrackingID << " already exists.\n";
        return false;
    }

    root = insert(root, val);
    return true;
}

AVLTreeNode *AVLTree::insert(AVLTreeNode *node, Parcel *val)
{
    if (node == nullptr)
    {
        AVLTreeNode *newNode = new AVLTreeNode(val);
        size++;
        return newNode;
    }

    if (val->TrackingID < node->data->TrackingID)
    {
        node->left = insert(node->left, val);
    }

    else if (val->TrackingID > node->data->TrackingID)
    {
        node->right = insert(node->right, val);
    }

    updateHeight(node);

    int balanceFactor = getBalance(node);

    if (balanceFactor > 1 && val->TrackingID < node->left->data->TrackingID)
    {
        return rotateRight(node); // LL
    }
    else if (balanceFactor > 1 && val->TrackingID > node->left->data->TrackingID)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node); // LR
    }
    else if (balanceFactor < -1 && val->TrackingID > node->right->data->TrackingID)
    {
        return rotateLeft(node); // RR
    }
    else if (balanceFactor < -1 && val->TrackingID < node->right->data->TrackingID)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node); // RL
    }

    return node;
}

void AVLTree::remove(const string &id)
{
    if (search(id) == nullptr)
    {
        cout << "Error: Cannot remove. No parcel with tracking ID " << id << " exists.\n";
        return;
    }

    root = remove(root, id);
}

AVLTreeNode *AVLTree::remove(AVLTreeNode *node, const string &id)
{
    if (node == nullptr)
    {
        return nullptr;
    }

    if (id < node->data->TrackingID)
    {
        node->left = remove(node->left, id);
    }
    else if (id > node->data->TrackingID)
    {
        node->right = remove(node->right, id);
    }
    else
    {
        if (node->left == nullptr && node->right == nullptr)
        {
            delete node;
            size--;
            return nullptr;
        }
        else if (node->right == nullptr)
        {
            AVLTreeNode *del = node->left;
            delete node;
            size--;
            return del;
        }
        else if (node->left == nullptr)
        {
            AVLTreeNode *del = node->right;
            delete node;
            size--;
            return del;
        }
        else
        {
            AVLTreeNode *del = node->right;
            while (del->left != nullptr)
            {
                del = del->left;
            }

            node->data = del->data;
            node->right = remove(node->right, del->data->TrackingID);
        }
    }

    updateHeight(node);

    int balanceFactor = getBalance(node);

    if (balanceFactor > 1 && getBalance(node->left) >= 0)
    {
        return rotateRight(node); // LL
    }
    else if (balanceFactor > 1 && getBalance(node->left) < 0)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node); // LR
    }
    else if (balanceFactor < -1 && getBalance(node->right) <= 0)
    {
        return rotateLeft(node); // RR
    }
    else if (balanceFactor < -1 && getBalance(node->right) > 0)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node); // RL
    }

    return node;
}

Parcel *AVLTree::search(const string &id) const
{
    return search(root, id);
}

Parcel *AVLTree::search(AVLTreeNode *node, const string &id) const
{
    if (node == nullptr)
    {
        return nullptr;
    }

    if (id < node->data->TrackingID)
    {
        return search(node->left, id);
    }
    else if (id > node->data->TrackingID)
    {
        return search(node->right, id);
    }

    return node->data;
}

void AVLTree::inOrder(AVLTreeNode *node) const
{
    if (node == nullptr)
    {
        return;
    }

    inOrder(node->left);
    cout << left << setw(14) << node->data->TrackingID
         << setw(14) << node->data->CustomerID
         << setw(32) << (node->data->source + " -> " + node->data->destination)
         << "          " << toString(node->data->status) << endl;
    inOrder(node->right);
}

void AVLTree::inOrder() const
{
    inOrder(root);
}

void AVLTree::preOrder(AVLTreeNode *node) const
{
    if (node == nullptr)
    {
        return;
    }

    cout << left << setw(14) << node->data->TrackingID
         << setw(14) << node->data->CustomerID
         << setw(32) << (node->data->source + " -> " + node->data->destination)
         << "          " << toString(node->data->status) << endl;
    preOrder(node->left);
    preOrder(node->right);
}

void AVLTree::preOrder() const
{
    preOrder(root);
}

void AVLTree::postOrder(AVLTreeNode *node) const
{
    if (node == nullptr)
    {
        return;
    }

    postOrder(node->left);
    postOrder(node->right);
    cout << left << setw(14) << node->data->TrackingID
         << setw(14) << node->data->CustomerID
         << setw(42) << (node->data->source + " -> " + node->data->destination)
         << "          " << toString(node->data->status) << endl;
}

void AVLTree::postOrder() const
{
    postOrder(root);
}

int AVLTree::height() const
{
    return height(root) - 1;
}

int AVLTree::Size() const
{
    return size;
}

void AVLTree::destroy(AVLTreeNode *node)
{
    if (node == nullptr)
    {
        return;
    }

    destroy(node->left);
    destroy(node->right);

    delete node;
}

void AVLTree::clear()
{
    destroy(root);
    root = nullptr;
    size = 0;
}

AVLTree::~AVLTree()
{
    clear();
}