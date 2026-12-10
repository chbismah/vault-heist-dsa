#ifndef ALGORITHMTESTS_H
#define ALGORITHMTESTS_H

#include "TestRunner.h"
#include "../src/logic/Graph.h"
#include "../src/logic/AlgoResult.h"

class AlgorithmTests
{
private:
    TestRunner& runner;

    void makeGraph(Graph& graph, bool directed, int vertexCount, const int* data, int edgeCount);
    string orderText(const Graph& graph, const AlgoResult& result);

    void testContainers();
    void testTraversal();
    void testComponentsAndCycles();
    void testDijkstra();
    void testBellmanFord();
    void testSpanningTrees();
    void testTopological();
    void testBipartite();
    void testCuts();
    void testFlow();
    void testStepRecordingFlag();

public:
    AlgorithmTests(TestRunner& testRunner);
    void runAll();
};

#endif
