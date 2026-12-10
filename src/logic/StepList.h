#ifndef STEPLIST_H
#define STEPLIST_H

#include "AlgoStep.h"

class StepList
{
private:
    AlgoStep** steps;
    int count;
    int capacity;

    void grow();

public:
    StepList();
    ~StepList();
    StepList(const StepList&) = delete;
    StepList& operator=(const StepList&) = delete;

    void add(const AlgoStep& step);
    AlgoStep* get(int index) const;
    AlgoStep* last() const;
    int size() const;
    void clear();
    void removeLast();
};

#endif
