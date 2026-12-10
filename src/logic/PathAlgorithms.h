#ifndef PATHALGORITHMS_H
#define PATHALGORITHMS_H

#include "Graph.h"
#include "AlgoStep.h"
#include "AlgoResult.h"
#include "StepList.h"
#include "MinHeap.h"
#include "IntList.h"

class PathAlgorithms
{
private:
    void record(StepList* steps, AlgoStep& step, const string& action, const string& message);
    void loadHeap(AlgoStep& step, const MinHeap& heap);
    void loadDistances(AlgoStep& step, const AlgoResult& result, int vertexCount);
    string distText(int value);

public:
    void dijkstra(const Graph& graph, int source, const IntList* preferred, bool decisions,
                  AlgoResult& result, StepList* steps);
    void bellmanFord(const Graph& graph, int source, bool passDecisions, bool checkDecision,
                     AlgoResult& result, StepList* steps);
    int buildPath(const AlgoResult& result, int source, int target, int* path, int maxLength);
};

#endif
