#ifndef CUTALGORITHMS_H
#define CUTALGORITHMS_H

#include "Graph.h"
#include "AlgoStep.h"
#include "AlgoResult.h"
#include "StepList.h"
#include "IntList.h"

class CutAlgorithms
{
private:
    int timer;
    bool revealVerdicts;
    bool askDecisions;

    void record(StepList* steps, AlgoStep& step, const string& action, const string& message);
    void loadPath(AlgoStep& step, const IntList& path);
    void search(const Graph& graph, int u, int parentEdge, AlgoResult& result, AlgoStep& step,
                StepList* steps, IntList& path);

public:
    CutAlgorithms();
    void findBridgesAndCutVertices(const Graph& graph, bool reveal, bool decisions, AlgoResult& result, StepList* steps);
};

#endif
