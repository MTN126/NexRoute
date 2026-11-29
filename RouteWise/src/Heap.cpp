#include "Heap.h"

template <typename T>
Heap<T>::Heap(bool (*cmp)(T a, T b))
{
    higher = cmp;
    capacity = 10;
    size = 0;
    arr = new T[capacity];
}

template <typename T>
Heap<T>::~Heap()
{
    delete[] arr;
}

template <typename T>
void Heap<T>::grow()
{
    capacity = capacity * 2;
    T *bigger = new T[capacity];
    for (int i = 0; i < size; i++)
        bigger[i] = arr[i];
    delete[] arr;
    arr = bigger;
}

template <typename T>
void Heap<T>::siftUp(int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (higher(arr[i], arr[parent]))
        {
            T temp = arr[i];
            arr[i] = arr[parent];
            arr[parent] = temp;
            i = parent;
        }
        else
            break;
    }
}

template <typename T>
void Heap<T>::siftDown(int i)
{
    while (true)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int best = i;

        if (left < size && higher(arr[left], arr[best]))
            best = left;
        if (right < size && higher(arr[right], arr[best]))
            best = right;

        if (best == i)
            break;

        T temp = arr[i];
        arr[i] = arr[best];
        arr[best] = temp;
        i = best;
    }
}

template <typename T>
void Heap<T>::insert(T val)
{
    if (size == capacity)
        grow();
    arr[size] = val;
    siftUp(size);
    size++;
}

template <typename T>
T Heap<T>::extract()
{
    if (isEmpty())
    {
        cout << "Error: heap is empty." << endl;
        return T();
    }
    T best = arr[0];
    size--;
    arr[0] = arr[size];
    siftDown(0);
    return best;
}

template <typename T>
T Heap<T>::peek() const
{
    if (isEmpty())
    {
        cout << "Error: heap is empty." << endl;
        return T();
    }
    return arr[0];
}

template <typename T>
bool Heap<T>::isEmpty() const
{
    return size == 0;
}

template <typename T>
int Heap<T>::Size() const
{
    return size;
}

template <typename T>
void Heap<T>::clear()
{
    size = 0;
}
