#ifndef FLOWALGORITHMS_H
#define FLOWALGORITHMS_H

#include "Graph.h"
#include "AlgoStep.h"
#include "AlgoResult.h"
#include "StepList.h"
#include "IntQueue.h"

class FlowAlgorithms
{
private:
    void record(StepList* steps, AlgoStep& step, const string& action, const string& message);
    void loadQueue(AlgoStep& step, const IntQueue& queue);
    void loadFlows(AlgoStep& step, const int* flow, int edgeCount);
    bool residualBfs(const Graph& graph, int source, int sink, const int* flow, int* parentVertex,
                     int* parentEdge, int* parentDir, bool* reached, AlgoStep& step, StepList* steps);

public:
    void edmondsKarp(const Graph& graph, int source, int sink, bool decisions, AlgoResult& result, StepList* steps);
};

#endif
