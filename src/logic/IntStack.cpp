#include "IntStack.h"

IntStack::IntStack(int maxItems)
{
    if (maxItems < 1)
    {
        maxItems = 1;
    }
    capacity = maxItems;
    data = new int[capacity];
    top = -1;
}

IntStack::~IntStack()
{
    delete[] data;
}

bool IntStack::push(int value)
{
    if (top == capacity - 1)
    {
        return false;
    }
    top++;
    data[top] = value;
    return true;
}

int IntStack::pop()
{
    if (top == -1)
    {
        return -1;
    }
    int value = data[top];
    top--;
    return value;
}

int IntStack::peek() const
{
    if (top == -1)
    {
        return -1;
    }
    return data[top];
}

bool IntStack::isEmpty() const
{
    return top == -1;
}

int IntStack::size() const
{
    return top + 1;
}

int IntStack::itemAt(int position) const
{
    if (position < 0 || position > top)
    {
        return -1;
    }
    return data[position];
}

void IntStack::clear()
{
    top = -1;
}
