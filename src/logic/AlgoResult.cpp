#include "AlgoResult.h"

void AlgoResult::reset()
{
    success = false;
    flag = false;
    error = "";
    orderCount = 0;
    componentCount = 0;
    edgeOrderCount = 0;
    cycleCount = 0;
    totalValue = 0;
    witnessEdge = -1;
    for (int i = 0; i < Graph::MAX_V; i++)
    {
        order[i] = -1;
        parent[i] = -1;
        parentEdge[i] = -1;
        dist[i] = Graph::INF;
        component[i] = -1;
        color[i] = -1;
        disc[i] = 0;
        low[i] = 0;
        vertexMarked[i] = false;
    }
    for (int i = 0; i < Graph::MAX_E; i++)
    {
        edgeChosen[i] = false;
        edgeFlow[i] = 0;
        edgeOrder[i] = -1;
    }
    for (int i = 0; i < Graph::MAX_V + 1; i++)
    {
        cycle[i] = -1;
    }
}
