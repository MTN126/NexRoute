#include "BST.h"
#include <iomanip>

TreeNode::TreeNode(Parcel *p)
{
    this->data = p;
    left = right = nullptr;
}

BST::BST()
{
    root = nullptr;
    size = 0;
}

bool BST::isEmpty() const
{
    return (root == nullptr);
}

TreeNode *BST::insert(TreeNode *node, Parcel *val)
{
    if (node == nullptr)
    {
        TreeNode *newNode = new TreeNode(val);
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

    return node;
}

bool BST::insert(Parcel *val)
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

TreeNode *BST::remove(TreeNode *node, const string &id)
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
            TreeNode *del = node->left;
            delete node;
            size--;
            return del;
        }
        else if (node->left == nullptr)
        {
            TreeNode *del = node->right;
            delete node;
            size--;
            return del;
        }
        else
        {
            TreeNode *del = node->right;
            while (del->left != nullptr)
            {
                del = del->left;
            }

            node->data = del->data;
            node->right = remove(node->right, del->data->TrackingID);
        }
    }

    return node;
}

void BST::remove(const string &id)
{
    if (search(id) == nullptr)
    {
        cout << "Error: Cannot remove. No parcel with tracking ID " << id << " exists.\n";
        return;
    }

    root = remove(root, id);
}

Parcel *BST::search(const string &id) const
{
    return search(root, id);
}

Parcel *BST::search(TreeNode *node, const string &id) const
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

int BST::height(TreeNode *node) const
{
    if (node == nullptr)
    {
        return -1;
    }

    return 1 + max(height(node->left), height(node->right));
}

int BST::height() const
{
    return height(root);
}

void BST::inOrder(TreeNode *node) const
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

void BST::inOrder() const
{
    inOrder(root);
}

void BST::preOrder(TreeNode *node) const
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

void BST::preOrder() const
{
    preOrder(root);
}

void BST::postOrder(TreeNode *node) const
{
    if (node == nullptr)
    {
        return;
    }

    postOrder(node->left);
    postOrder(node->right);
    cout << left << setw(14) << node->data->TrackingID
         << setw(14) << node->data->CustomerID
         << setw(50) << (node->data->source + " -> " + node->data->destination)
         << "          " << toString(node->data->status) << endl;
}

void BST::postOrder() const
{
    postOrder(root);
}

int BST::Size() const
{
    return size;
}

void BST::destroy(TreeNode* node) 
{
    if (node == nullptr)
    {
        return;
    }

    destroy(node->left);
    destroy(node->right);

    delete node;
}

void BST::clear() 
{
    destroy(root);
    root = nullptr;
    size = 0;
}

BST::~BST()
{
    clear();
}