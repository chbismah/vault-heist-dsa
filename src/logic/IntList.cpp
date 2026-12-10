#include "IntList.h"

IntList::IntList()
{
    capacity = 8;
    count = 0;
    data = new int[capacity];
}

IntList::~IntList()
{
    delete[] data;
}

void IntList::grow()
{
    int newCapacity = capacity * 2;
    int* bigger = new int[newCapacity];
    for (int i = 0; i < count; i++)
    {
        bigger[i] = data[i];
    }
    delete[] data;
    data = bigger;
    capacity = newCapacity;
}

void IntList::add(int value)
{
    if (count == capacity)
    {
        grow();
    }
    data[count] = value;
    count++;
}

int IntList::get(int index) const
{
    if (index < 0 || index >= count)
    {
        return -1;
    }
    return data[index];
}

void IntList::set(int index, int value)
{
    if (index >= 0 && index < count)
    {
        data[index] = value;
    }
}

int IntList::size() const
{
    return count;
}

bool IntList::isEmpty() const
{
    return count == 0;
}

bool IntList::contains(int value) const
{
    return indexOf(value) != -1;
}

int IntList::indexOf(int value) const
{
    for (int i = 0; i < count; i++)
    {
        if (data[i] == value)
        {
            return i;
        }
    }
    return -1;
}

void IntList::removeAt(int index)
{
    if (index < 0 || index >= count)
    {
        return;
    }
    for (int i = index; i < count - 1; i++)
    {
        data[i] = data[i + 1];
    }
    count--;
}

void IntList::removeLast()
{
    if (count > 0)
    {
        count--;
    }
}

int IntList::last() const
{
    if (count == 0)
    {
        return -1;
    }
    return data[count - 1];
}

void IntList::clear()
{
    count = 0;
}

void IntList::copyFrom(const IntList& other)
{
    clear();
    for (int i = 0; i < other.size(); i++)
    {
        add(other.get(i));
    }
}
