#include "HashTable.h"
#include <iomanip>

HashSlot::HashSlot()
{
    data = nullptr;
    state = EMPTY;
}

HashTable::HashTable()
{
    capacity = 16;
    count = 0;
    deletedCount = 0;
    table = new HashSlot[capacity];
}

HashTable::~HashTable()
{
    delete[] table;
}

int HashTable::hashFunction(const string &key) const
{
    unsigned int hash = 0;
    for (int i = 0; key[i] != '\0'; i++)
    {
        hash = hash * 31 + (unsigned char)key[i];
    }

    return (hash % capacity);
}

void HashTable::rehash(int newCapacity)
{
    cout << "Hash table is getting full. Resizing from " << capacity << " to " << newCapacity << " slots...\n";

    int oldCapacity = capacity;
    HashSlot *oldTable = table;
    table = new HashSlot[newCapacity];

    capacity = newCapacity;
    count = 0;
    deletedCount = 0;

    for (int i = 0; i < oldCapacity; i++)
    {
        if (oldTable[i].state == OCCUPIED)
        {
            Parcel *p = oldTable[i].data;
            int index = hashFunction(p->TrackingID);
            int probes = 0;

            while (probes < capacity)
            {
                if (table[index].state == EMPTY)
                {
                    table[index].data = p;
                    table[index].state = OCCUPIED;
                    count++;
                    break;
                }
                index = (index + 1) % capacity;
                probes++;
            }
        }
    }

    delete[] oldTable;

    cout << "Resize complete. " << count << " parcel(s) re-inserted.\n";
}

bool HashTable::insert(Parcel *p)
{
    if (p == nullptr)
    {
        cout << "Error: Cannot insert a null parcel into the hash table.\n";
        return false;
    }

    if (search(p->TrackingID) != nullptr)
    {
        cout << "Error: A parcel with tracking ID " << p->TrackingID << " already exists in the hash table.\n";
        return false;
    }

    if ((float)(count + deletedCount + 1) / capacity > 0.7f)
    {
        rehash(capacity * 2);
    }

    int index = hashFunction(p->TrackingID);
    int probes = 0;

    while (probes < capacity)
    {
        if (table[index].state == EMPTY)
        {
            table[index].data = p;
            table[index].state = OCCUPIED;
            count++;
            return true;
        }
        if (table[index].state == DELETED)
        {
            table[index].data = p;
            table[index].state = OCCUPIED;
            count++;
            deletedCount--;
            return true;
        }
        index = (index + 1) % capacity;
        probes++;
    }

    cout << "Error: The hash table is full. Parcel " << p->TrackingID << " could not be inserted.\n";
    return false;
}

Parcel *HashTable::search(const string &id) const
{
    int index = hashFunction(id);
    int probes = 0;

    while (probes < capacity)
    {
        if (table[index].state == EMPTY)
        {
            return nullptr;
        }
        if (table[index].state == OCCUPIED && table[index].data->TrackingID == id)
        {
            return table[index].data;
        }
        index = (index + 1) % capacity;
        probes++;
    }

    return nullptr;
}

bool HashTable::remove(const string &id)
{
    int index = hashFunction(id);
    int probes = 0;

    while (probes < capacity)
    {
        if (table[index].state == EMPTY)
        {
            cout << "Error: Cannot remove. No parcel with tracking ID " << id << " exists in the hash table.\n";
            return false;
        }
        if (table[index].state == OCCUPIED && table[index].data->TrackingID == id)
        {
            table[index].data = nullptr;
            table[index].state = DELETED;
            count--;
            deletedCount++;
            cout << "Parcel " << id << " removed from the hash table.\n";
            return true;
        }
        index = (index + 1) % capacity;
        probes++;
    }

    cout << "Error: Cannot remove. No parcel with tracking ID " << id << " exists in the hash table.\n";
    return false;
}

void HashTable::clear()
{
    for (int i = 0; i < capacity; i++)
    {
        table[i].data = nullptr;
        table[i].state = EMPTY;
    }

    deletedCount = 0;
    count = 0;
}

int HashTable::Size() const
{
    return count;
}

int HashTable::Capacity() const
{
    return capacity;
}

bool HashTable::isEmpty() const
{
    return count == 0;
}

float HashTable::loadFactor() const
{
    if (capacity == 0)
    {
        return 0.0f;
    }

    return (float)count / capacity;
}

void HashTable::display() const
{
    cout << "\n"
         << setfill('=') << setw(24) << "" << " HASH TABLE " << setw(25) << "" << setfill(' ') << "\n";

    if (isEmpty())
    {
        cout << "The hash table is empty.\n";
        return;
    }

    cout << setfill('-') << setw(61) << "" << setfill(' ') << "\n";
    cout << "| " << left << setw(6) << "SLOT"
         << "| " << setw(10) << "STATE"
         << "| " << setw(14) << "TRACKING ID"
         << "| " << setw(14) << "CUSTOMER ID"
         << "| " << setw(6) << "HASH"
         << "|\n";
    cout << setfill('-') << setw(61) << "" << setfill(' ') << "\n";

    for (int i = 0; i < capacity; i++)
    {
        cout << "| " << left << setw(6) << i;

        if (table[i].state == OCCUPIED)
        {
            cout << "| " << setw(10) << "OCCUPIED"
                 << "| " << setw(14) << table[i].data->TrackingID
                 << "| " << setw(14) << table[i].data->CustomerID
                 << "| " << setw(6) << hashFunction(table[i].data->TrackingID)
                 << "|\n";
        }
        else if (table[i].state == DELETED)
        {
            cout << "| " << setw(10) << "DELETED"
                 << "| " << setw(14) << "-"
                 << "| " << setw(14) << "-"
                 << "| " << setw(6) << "-"
                 << "|\n";
        }
        else
        {
            cout << "| " << setw(10) << "EMPTY"
                 << "| " << setw(14) << "-"
                 << "| " << setw(14) << "-"
                 << "| " << setw(6) << "-"
                 << "|\n";
        }
    }

    cout << setfill('-') << setw(61) << "" << setfill(' ') << "\n";
    cout << "Capacity       : " << capacity << "\n";
    cout << "Stored parcels : " << count << "\n";
    cout << "Deleted slots  : " << deletedCount << "\n";
    cout << "Load factor    : " << loadFactor() << "\n";
    cout << "Note: if HASH differs from SLOT, the parcel was moved by probing.\n";
}