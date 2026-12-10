#ifndef ALGORESULT_H
#define ALGORESULT_H

#include "Graph.h"
#include <string>

using namespace std;

struct AlgoResult
{
    bool success;
    bool flag;
    string error;
    int order[Graph::MAX_V];
    int orderCount;
    int parent[Graph::MAX_V];
    int parentEdge[Graph::MAX_V];
    int dist[Graph::MAX_V];
    int component[Graph::MAX_V];
    int componentCount;
    int color[Graph::MAX_V];
    int disc[Graph::MAX_V];
    int low[Graph::MAX_V];
    bool vertexMarked[Graph::MAX_V];
    bool edgeChosen[Graph::MAX_E];
    int edgeFlow[Graph::MAX_E];
    int edgeOrder[Graph::MAX_E];
    int edgeOrderCount;
    int cycle[Graph::MAX_V + 1];
    int cycleCount;
    int totalValue;
    int witnessEdge;

    void reset();
};

#endif
