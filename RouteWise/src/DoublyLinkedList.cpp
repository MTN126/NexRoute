#include "DoublyLinkedList.h"

template <typename T>
DNode<T>::DNode(T val)
{
    data = val;
    NextPtr = nullptr;
    PrevPtr = nullptr;
}

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList()
{
    head = nullptr;
    tail = nullptr;
    size = 0;
}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList()
{
    clear();
}

template <typename T>
void DoublyLinkedList<T>::append(T val)
{
    DNode<T> *node = new DNode<T>(val);
    if (isEmpty())
    {
        head = node;
        tail = node;
    }
    else
    {
        tail->NextPtr = node;
        node->PrevPtr = tail;
        tail = node;
    }
    size++;
}

template <typename T>
void DoublyLinkedList<T>::removeLast()
{
    if (isEmpty())
    {
        cout << "Error: list is empty." << endl;
        return;
    }
    DNode<T> *old = tail;
    tail = tail->PrevPtr;
    if (tail == nullptr)
        head = nullptr;
    else
        tail->NextPtr = nullptr;
    delete old;
    size--;
}

template <typename T>
bool DoublyLinkedList<T>::remove(T val)
{
    DNode<T> *cur = head;
    while (cur != nullptr && cur->data != val)
        cur = cur->NextPtr;

    if (cur == nullptr)
        return false;

    if (cur->PrevPtr == nullptr)
        head = cur->NextPtr;
    else
        cur->PrevPtr->NextPtr = cur->NextPtr;

    if (cur->NextPtr == nullptr)
        tail = cur->PrevPtr;
    else
        cur->NextPtr->PrevPtr = cur->PrevPtr;

    delete cur;
    size--;
    return true;
}

template <typename T>
T DoublyLinkedList<T>::at(int index) const
{
    if (index < 0 || index >= size)
    {
        cout << "Error: index out of range." << endl;
        return T();
    }
    DNode<T> *cur = head;
    for (int i = 0; i < index; i++)
        cur = cur->NextPtr;
    return cur->data;
}

template <typename T>
bool DoublyLinkedList<T>::isEmpty() const
{
    return size == 0;
}

template <typename T>
int DoublyLinkedList<T>::Size() const
{
    return size;
}

template <typename T>
void DoublyLinkedList<T>::clear()
{
    while (head != nullptr)
    {
        DNode<T> *old = head;
        head = head->NextPtr;
        delete old;
    }
    tail = nullptr;
    size = 0;
}

template <typename T>
void DoublyLinkedList<T>::displayForward() const
{
    for (DNode<T> *cur = head; cur != nullptr; cur = cur->NextPtr)
        cout << cur->data << " ";
    cout << endl;
}

template <typename T>
void DoublyLinkedList<T>::displayBackward() const
{
    for (DNode<T> *cur = tail; cur != nullptr; cur = cur->PrevPtr)
        cout << cur->data << " ";
    cout << endl;
}
