#ifndef VALIDATOR_H
#define VALIDATOR_H

#include "Graph.h"
#include "AlgoResult.h"
#include "ValidationReport.h"

class Validator
{
private:
    void markReachable(const Graph& graph, int source, int skipVertex, int skipEdge, bool* reached);

public:
    int countComponents(const Graph& graph, int skipVertex, int skipEdge);
    bool isReachable(const Graph& graph, int from, int to);
    bool edgeOnCycle(const Graph& graph, int edgeId);

    void checkRepresentations(const Graph& graph, int reportedDegreeSum, ValidationReport& report);
    void checkTraversal(const Graph& graph, int source, const AlgoResult& result, const string& name,
                        ValidationReport& report);
    void checkComponents(const Graph& graph, const AlgoResult& result, int expectedCount, ValidationReport& report);
    void checkCycle(const Graph& graph, const AlgoResult& result, bool expectedCycle, ValidationReport& report);
    void checkShortestPaths(const Graph& graph, int source, int target, const AlgoResult& result, int expectedCost,
                            ValidationReport& report);
    void checkBellmanFord(const Graph& graph, int source, const AlgoResult& result, bool expectNegativeCycle,
                          ValidationReport& report);
    void checkSpanningTree(const Graph& graph, const AlgoResult& result, int otherTotal, int expectedTotal,
                           const string& name, ValidationReport& report);
    void checkTopologicalOrder(const Graph& graph, const AlgoResult& result, bool expectCycle, ValidationReport& report);
    void checkBipartite(const Graph& graph, const AlgoResult& result, bool expectBipartite, ValidationReport& report);
    void checkCuts(const Graph& graph, const AlgoResult& result, ValidationReport& report);
    void checkFlow(const Graph& graph, int source, int sink, const AlgoResult& result, int expectedFlow,
                   ValidationReport& report);
    void checkRoute(const Graph& graph, const int* route, int length, int source, int target, int bestCost,
                    ValidationReport& report);
};

#endif
