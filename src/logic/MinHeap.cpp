#include "MinHeap.h"

MinHeap::MinHeap(int startCapacity)
{
    if (startCapacity < 4)
    {
        startCapacity = 4;
    }
    capacity = startCapacity;
    count = 0;
    keys = new int[capacity];
    values = new int[capacity];
    tags = new int[capacity];
}

MinHeap::~MinHeap()
{
    delete[] keys;
    delete[] values;
    delete[] tags;
}

bool MinHeap::isSmaller(int a, int b) const
{
    if (keys[a] != keys[b])
    {
        return keys[a] < keys[b];
    }
    if (values[a] != values[b])
    {
        return values[a] < values[b];
    }
    return tags[a] < tags[b];
}

void MinHeap::swapItems(int a, int b)
{
    int temp = keys[a];
    keys[a] = keys[b];
    keys[b] = temp;
    temp = values[a];
    values[a] = values[b];
    values[b] = temp;
    temp = tags[a];
    tags[a] = tags[b];
    tags[b] = temp;
}

void MinHeap::siftUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (isSmaller(index, parent))
        {
            swapItems(index, parent);
            index = parent;
        }
        else
        {
            break;
        }
    }
}

void MinHeap::siftDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;
        if (left < count && isSmaller(left, smallest))
        {
            smallest = left;
        }
        if (right < count && isSmaller(right, smallest))
        {
            smallest = right;
        }
        if (smallest == index)
        {
            break;
        }
        swapItems(index, smallest);
        index = smallest;
    }
}

void MinHeap::grow()
{
    int newCapacity = capacity * 2;
    int* newKeys = new int[newCapacity];
    int* newValues = new int[newCapacity];
    int* newTags = new int[newCapacity];
    for (int i = 0; i < count; i++)
    {
        newKeys[i] = keys[i];
        newValues[i] = values[i];
        newTags[i] = tags[i];
    }
    delete[] keys;
    delete[] values;
    delete[] tags;
    keys = newKeys;
    values = newValues;
    tags = newTags;
    capacity = newCapacity;
}

void MinHeap::push(int key, int value, int tag)
{
    if (count == capacity)
    {
        grow();
    }
    keys[count] = key;
    values[count] = value;
    tags[count] = tag;
    count++;
    siftUp(count - 1);
}

bool MinHeap::popMin(int& key, int& value, int& tag)
{
    if (count == 0)
    {
        return false;
    }
    key = keys[0];
    value = values[0];
    tag = tags[0];
    count--;
    if (count > 0)
    {
        keys[0] = keys[count];
        values[0] = values[count];
        tags[0] = tags[count];
        siftDown(0);
    }
    return true;
}

bool MinHeap::isEmpty() const
{
    return count == 0;
}

int MinHeap::size() const
{
    return count;
}

int MinHeap::keyAt(int index) const
{
    if (index < 0 || index >= count)
    {
        return 0;
    }
    return keys[index];
}

int MinHeap::valueAt(int index) const
{
    if (index < 0 || index >= count)
    {
        return -1;
    }
    return values[index];
}

int MinHeap::tagAt(int index) const
{
    if (index < 0 || index >= count)
    {
        return -1;
    }
    return tags[index];
}

void MinHeap::clear()
{
    count = 0;
}
