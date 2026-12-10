#include "IntQueue.h"

IntQueue::IntQueue(int maxItems)
{
    if (maxItems < 1)
    {
        maxItems = 1;
    }
    capacity = maxItems;
    data = new int[capacity];
    front = 0;
    rear = -1;
    count = 0;
}

IntQueue::~IntQueue()
{
    delete[] data;
}

bool IntQueue::enqueue(int value)
{
    if (count == capacity)
    {
        return false;
    }
    rear = (rear + 1) % capacity;
    data[rear] = value;
    count++;
    return true;
}

int IntQueue::dequeue()
{
    if (count == 0)
    {
        return -1;
    }
    int value = data[front];
    front = (front + 1) % capacity;
    count--;
    return value;
}

int IntQueue::peek() const
{
    if (count == 0)
    {
        return -1;
    }
    return data[front];
}

bool IntQueue::isEmpty() const
{
    return count == 0;
}

int IntQueue::size() const
{
    return count;
}

int IntQueue::itemAt(int position) const
{
    if (position < 0 || position >= count)
    {
        return -1;
    }
    return data[(front + position) % capacity];
}

bool IntQueue::contains(int value) const
{
    for (int i = 0; i < count; i++)
    {
        if (itemAt(i) == value)
        {
            return true;
        }
    }
    return false;
}

bool IntQueue::removeValue(int value)
{
    if (!contains(value))
    {
        return false;
    }
    int oldCount = count;
    bool removed = false;
    for (int i = 0; i < oldCount; i++)
    {
        int item = dequeue();
        if (item == value && !removed)
        {
            removed = true;
        }
        else
        {
            enqueue(item);
        }
    }
    return true;
}

void IntQueue::clear()
{
    front = 0;
    rear = -1;
    count = 0;
}
