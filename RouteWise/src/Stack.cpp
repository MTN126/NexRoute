#include "Stack.h"

template <typename T>
StackNode<T>::StackNode(T val)
{
    data = val;
    NextPtr = nullptr;
}

template <typename T>
Stack<T>::Stack()
{
    top = nullptr;
    size = 0;
}

template <typename T>
Stack<T>::~Stack()
{
    clear();
}

template <typename T>
void Stack<T>::push(T val)
{
    StackNode<T> *node = new StackNode<T>(val);
    node->NextPtr = top;
    top = node;
    size++;
}

template <typename T>
T Stack<T>::pop()
{
    if (isEmpty())
    {
        cout << "Error: stack is empty." << endl;
        return T();
    }
    StackNode<T> *old = top;
    T value = old->data;
    top = top->NextPtr;
    delete old;
    size--;
    return value;
}

template <typename T>
T Stack<T>::peek() const
{
    if (isEmpty())
    {
        cout << "Error: stack is empty." << endl;
        return T();
    }
    return top->data;
}

template <typename T>
bool Stack<T>::isEmpty() const
{
    return size == 0;
}

template <typename T>
int Stack<T>::Size() const
{
    return size;
}

template <typename T>
void Stack<T>::clear()
{
    while (top != nullptr)
    {
        StackNode<T> *old = top;
        top = top->NextPtr;
        delete old;
    }
    size = 0;
}
