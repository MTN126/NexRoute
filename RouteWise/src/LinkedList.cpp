#include "LinkedList.h"

template <typename T>
Node<T>::Node() : data(0), NextPtr(nullptr) {}

template <typename T>
Node<T>::Node(T data) : NextPtr(nullptr)
{
    this->data = data;
}

template <typename T>
LinkedList<T>::LinkedList() : head(nullptr), tail(nullptr), size(0) {}

template <typename T>
bool LinkedList<T>::isEmpty() const
{
    return (head == nullptr);
}

template <typename T>
void LinkedList<T>::push_front(T val)
{
    Node<T> *newNode = new Node<T>(val);
    size++;
    if (isEmpty())
    {
        head = tail = newNode;
        return;
    }

    newNode->NextPtr = head;
    head = newNode;
}

template <typename T>
void LinkedList<T>::push_back(T val)
{
    Node<T> *newNode = new Node<T>(val);
    size++;
    if (isEmpty())
    {
        head = tail = newNode;
        return;
    }

    tail->NextPtr = newNode;
    tail = newNode;
}

template <typename T>
void LinkedList<T>::pop_front()
{
    Node<T> *m = head;
    if (isEmpty())
    {
        cout << "Error: Cannot remove from the front. The list is empty.\n";
        return;
    }

    if (head == tail)
    {
        delete m;
        head = nullptr;
        tail = nullptr;
        size--;
        return;
    }
    else
    {
        head = head->NextPtr;
        delete m;
        size--;
    }
}

template <typename T>
void LinkedList<T>::pop_back()
{
    Node<T> *m = head;
    Node<T> *temp = tail;

    if (isEmpty())
    {
        cout << "Error: Cannot remove from the back. The list is empty.\n";
        return;
    }

    if (head == tail)
    {
        delete temp;
        head = nullptr;
        tail = nullptr;
        size--;
        return;
    }
    else
    {
        while (m->NextPtr != tail)
        {
            m = m->NextPtr;
        }
        tail = m;
        m->NextPtr = nullptr;
        delete temp;
    }
    size--;
}

template <typename T>
int LinkedList<T>::search(T key) const
{
    Node<T> *n = head;
    int index = 0;
    while (n != nullptr)
    {
        if (key == n->data)
        {
            return index;
        }

        n = n->NextPtr;
        index++;
    }
    return -1;
}

template <typename T>
void LinkedList<T>::insertAt(int pos, T val)
{
    if (pos < 0 || pos > size)
    {
        cout << "Error: Cannot insert. Position " << pos << " is out of range.\n";
        return;
    }

    if (pos == 0)
    {
        push_front(val);
        return;
    }

    if (pos == size)
    {
        push_back(val);
        return;
    }

    else
    {
        Node<T> *newNode = new Node<T>(val);
        size++;
        Node<T> *n = head;

        for (int i = 0; i < pos; i++)
        {
            if (i == pos - 1)
            {
                newNode->NextPtr = n->NextPtr;
                n->NextPtr = newNode;
                return;
            }
            n = n->NextPtr;
        }
    }
}

template <typename T>
void LinkedList<T>::deleteAt(int pos)
{
    Node<T> *n = head;
    Node<T> *tempPtr = nullptr;

    if (pos < 0 || pos >= size)
    {
        cout << "Error: Cannot delete. Position " << pos << " is out of range.\n";
        return;
    }

    if (pos == 0)
    {
        pop_front();
        return;
    }

    if (pos == size - 1)
    {
        pop_back();
        return;
    }

    for (int i = 0; i < size; i++)
    {
        if (i == pos - 1)
        {
            tempPtr = n->NextPtr;
            n->NextPtr = tempPtr->NextPtr;
            delete tempPtr;
            size--;
            return;
        }
        n = n->NextPtr;
    }
}

template <typename T>
void LinkedList<T>::update(int pos, T val)
{
    Node<T> *n = head;
    if (pos < 0 || pos >= size)
    {
        cout << "Error: Cannot update. Position " << pos << " is out of range.\n";
        return;
    }

    for (int i = 0; i < size; i++)
    {
        if (i == pos)
        {
            n->data = val;
        }
        n = n->NextPtr;
    }
}

template <typename T>
void LinkedList<T>::clear()
{
    while (head != nullptr)
    {
        pop_front();
    }
}

template <typename T>
T LinkedList<T>::at(int index) const
{
    if (index < 0 || index >= size)
    {
        cout << "Error: Cannot access element. Index " << index << " is out of range.\n";
        return T();
    }

    Node<T> *node = head; 
    for (int i = 0; i < index; i++)
    {
        node = node->NextPtr;
    }
    
    return node->data;
}

template <typename T>
void LinkedList<T>::reverse()
{
    Node<T> *curr = head;
    Node<T> *prev = nullptr;
    Node<T> *next = nullptr;
    Node<T> *newTail = head;

    while (curr != nullptr)
    {
        next = curr->NextPtr;
        curr->NextPtr = prev;
        prev = curr;
        curr = next;
        head = prev;
        tail = newTail;
    }
}

template <typename T>
int LinkedList<T>::Size() const
{
    return size;
}

template <typename T>
void LinkedList<T>::display() const
{
    if (isEmpty())
    {
        cout << "The list is empty.\n";
        return;
    }

    Node<T> *n = head;

    while (n != nullptr)
    {
        cout << n->data << "->";
        n = n->NextPtr;
    }
    cout << "NULL";
    cout << endl;
}

template <typename T>
LinkedList<T>::~LinkedList()
{
    clear();
}