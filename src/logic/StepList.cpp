#include "StepList.h"

StepList::StepList()
{
    capacity = 32;
    count = 0;
    steps = new AlgoStep*[capacity];
}

StepList::~StepList()
{
    clear();
    delete[] steps;
}

void StepList::grow()
{
    int newCapacity = capacity * 2;
    AlgoStep** bigger = new AlgoStep*[newCapacity];
    for (int i = 0; i < count; i++)
    {
        bigger[i] = steps[i];
    }
    delete[] steps;
    steps = bigger;
    capacity = newCapacity;
}

void StepList::add(const AlgoStep& step)
{
    if (count == capacity)
    {
        grow();
    }
    steps[count] = new AlgoStep(step);
    count++;
}

AlgoStep* StepList::get(int index) const
{
    if (index < 0 || index >= count)
    {
        return NULL;
    }
    return steps[index];
}

AlgoStep* StepList::last() const
{
    if (count == 0)
    {
        return NULL;
    }
    return steps[count - 1];
}

int StepList::size() const
{
    return count;
}

void StepList::clear()
{
    for (int i = 0; i < count; i++)
    {
        delete steps[i];
        steps[i] = NULL;
    }
    count = 0;
}

void StepList::removeLast()
{
    if (count > 0)
    {
        count--;
        delete steps[count];
        steps[count] = NULL;
    }
}
