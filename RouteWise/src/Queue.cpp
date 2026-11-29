#include "Queue.h"

template <typename T>
QueueNode<T>::QueueNode(T val)
{
    data = val;
    next = nullptr;
}

template <typename T>
Queue<T>::Queue()
{
    size = 0;
    front = rear = nullptr;
}

template <typename T>
bool Queue<T>::isEmpty() const
{
    return (front == nullptr);
}

template <typename T>
void Queue<T>::enqueue(T val)
{
    QueueNode<T> *node = new QueueNode<T>(val);
    size++;

    if (front == nullptr)
    {
        front = rear = node;
        return;
    }

    rear->next = node;
    rear = node;
}

template <typename T>
void Queue<T>::enqueueFront(T val)
{
    QueueNode<T> *node = new QueueNode<T>(val);
    size++;

    if (front == nullptr)
    {
        front = rear = node;
        return;
    }

    node->next = front;
    front = node;
}

template <typename T>
T Queue<T>::dequeue()
{
    if (isEmpty())
    {
        cout << "Error: Cannot dequeue. The queue is empty.\n";
        return T();
    }
    QueueNode<T> *delNode = front;
    T value = delNode->data;

    if (front->next == nullptr)
    {
        delete delNode;
        front = rear = nullptr;
        size--;
        return value;
    }

    front = front->next;
    delete delNode;
    size--;
    return value;
}

template <typename T>
T Queue<T>::Front() const
{
    if (isEmpty())
    {
        cout << "Error: Cannot access the front element. The queue is empty.\n";
        return T();
    }

    return front->data;
}

template <typename T>
T Queue<T>::at(int index)
{
    if (index < 0 || index >= size)
        return T();

    QueueNode<T> *current = front;

    for (int i = 0; i < index; i++)
    {
        current = current->next;
    }

    return current->data;
}

template <typename T>
int Queue<T>::Size() const
{
    return size;
}

template <typename T>
void Queue<T>::clear()
{
    if (isEmpty())
    {
        return;
    }

    while (!isEmpty())
    {
        dequeue();
    }

    front = rear = nullptr;
    size = 0;
}

template <typename T>
void Queue<T>::display() const
{
    QueueNode<T> *start = front;

    if (isEmpty())
    {
        return;
    }

    while (start != nullptr)
    {
        cout << start->data << "->";
        start = start->next;
    }

    cout << "NULL\n";
}

template <typename T>
Queue<T>::~Queue()
{
    clear();
}
