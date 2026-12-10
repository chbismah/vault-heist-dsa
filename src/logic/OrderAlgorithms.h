#ifndef ORDERALGORITHMS_H
#define ORDERALGORITHMS_H

#include "Graph.h"
#include "AlgoStep.h"
#include "AlgoResult.h"
#include "StepList.h"
#include "IntQueue.h"
#include "IntList.h"

class OrderAlgorithms
{
private:
    void record(StepList* steps, AlgoStep& step, const string& action, const string& message);
    void loadQueue(AlgoStep& step, const IntQueue& queue, const string& name);
    void findRemainingCycle(const Graph& graph, const bool* removed, AlgoResult& result);
    void buildOddCycle(const Graph& graph, int u, int v, const int* parent, const int* depth, AlgoResult& result);

public:
    void kahn(const Graph& graph, const IntList* preferred, bool decisions, AlgoResult& result, StepList* steps);
    void bipartite(const Graph& graph, bool colorDecisions, bool conflictDecision, AlgoResult& result, StepList* steps);
};

#endif
