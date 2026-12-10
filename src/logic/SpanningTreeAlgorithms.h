#ifndef SPANNINGTREEALGORITHMS_H
#define SPANNINGTREEALGORITHMS_H

#include "Graph.h"
#include "AlgoStep.h"
#include "AlgoResult.h"
#include "StepList.h"
#include "MinHeap.h"
#include "UnionFind.h"
#include "IntList.h"

class SpanningTreeAlgorithms
{
private:
    void record(StepList* steps, AlgoStep& step, const string& action, const string& message);
    void loadUnionFind(AlgoStep& step, UnionFind& sets, int vertexCount);
    void loadRemaining(AlgoStep& step, const Graph& graph, const int* sorted, int from, int count);
    void loadHeap(AlgoStep& step, const MinHeap& heap);

public:
    void sortEdgesByWeight(const Graph& graph, int* sorted);
    void kruskal(const Graph& graph, bool decisions, AlgoResult& result, StepList* steps);
    void prim(const Graph& graph, int start, const IntList* preferred, bool decisions,
              AlgoResult& result, StepList* steps);
};

#endif
