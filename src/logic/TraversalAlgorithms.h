#ifndef TRAVERSALALGORITHMS_H
#define TRAVERSALALGORITHMS_H

#include "Graph.h"
#include "AlgoStep.h"
#include "AlgoResult.h"
#include "StepList.h"
#include "IntQueue.h"
#include "IntStack.h"
#include "IntList.h"

class TraversalAlgorithms
{
private:
    void record(StepList* steps, AlgoStep& step, const string& action, const string& message);
    void loadQueue(AlgoStep& step, const IntQueue& queue, const string& name);
    void loadStack(AlgoStep& step, const IntStack& stack);
    int distinctUnvisitedInStack(const IntStack& stack, const bool* visited, int vertexCount);
    bool cycleSearch(const Graph& graph, int u, int parentEdge, bool* visited, AlgoResult& result,
                     AlgoStep& step, StepList* steps, IntList& path);

public:
    void buildRepresentations(const Graph& graph, AlgoResult& result, StepList* steps);
    void bfs(const Graph& graph, int source, bool decisions, AlgoResult& result, StepList* steps);
    void dfs(const Graph& graph, int source, bool decisions, AlgoResult& result, StepList* steps);
    void connectedComponents(const Graph& graph, AlgoResult& result, StepList* steps);
    void detectCycle(const Graph& graph, AlgoResult& result, StepList* steps);
};

#endif
