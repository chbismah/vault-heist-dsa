#include "FlowAlgorithms.h"

void FlowAlgorithms::record(StepList* steps, AlgoStep& step, const string& action, const string& message)
{
    step.action = action;
    step.message = message;
    if (steps != NULL)
    {
        steps->add(step);
    }
    step.clearDecision();
}

void FlowAlgorithms::loadQueue(AlgoStep& step, const IntQueue& queue)
{
    step.clearItems("BFS queue on the residual graph", false, false);
    for (int i = 0; i < queue.size(); i++)
    {
        step.addItem(queue.itemAt(i), 0);
    }
}

void FlowAlgorithms::loadFlows(AlgoStep& step, const int* flow, int edgeCount)
{
    step.showFlow = true;
    for (int e = 0; e < edgeCount; e++)
    {
        step.edgeFlow[e] = flow[e];
    }
}

bool FlowAlgorithms::residualBfs(const Graph& graph, int source, int sink, const int* flow, int* parentVertex,
                                 int* parentEdge, int* parentDir, bool* reached, AlgoStep& step, StepList* steps)
{
    int n = graph.getVertexCount();
    for (int v = 0; v < n; v++)
    {
        reached[v] = false;
        parentVertex[v] = -1;
        parentEdge[v] = -1;
        parentDir[v] = 0;
        step.vertexState[v] = AlgoStep::UNSEEN;
        step.column[0][v] = AlgoStep::NO_VALUE;
    }
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        step.edgeState[e] = AlgoStep::UNSEEN;
    }
    IntQueue queue(n + 1);
    reached[source] = true;
    queue.enqueue(source);
    step.vertexState[source] = AlgoStep::FRONTIER;
    step.currentEdge = -1;
    loadQueue(step, queue);
    record(steps, step, "BFS_START", "Search the residual graph from " + graph.getVertex(source).label +
           " with BFS (fewest streets first).");
    while (!queue.isEmpty() && !reached[sink])
    {
        int u = queue.dequeue();
        step.vertexState[u] = AlgoStep::VISITED;
        AdjNode* walker = graph.getAdjacency(u);
        while (walker != NULL)
        {
            int v = walker->neighbor;
            int e = walker->edgeId;
            int residual = graph.getEdge(e).capacity - flow[e];
            if (!reached[v] && residual > 0)
            {
                reached[v] = true;
                parentVertex[v] = u;
                parentEdge[v] = e;
                parentDir[v] = 1;
                step.column[0][v] = u;
                step.vertexState[v] = AlgoStep::FRONTIER;
                step.edgeState[e] = AlgoStep::FRONTIER;
                queue.enqueue(v);
            }
            walker = walker->next;
        }
        walker = graph.getIncoming(u);
        while (walker != NULL)
        {
            int v = walker->neighbor;
            int e = walker->edgeId;
            if (!reached[v] && flow[e] > 0)
            {
                reached[v] = true;
                parentVertex[v] = u;
                parentEdge[v] = e;
                parentDir[v] = -1;
                step.column[0][v] = u;
                step.vertexState[v] = AlgoStep::FRONTIER;
                step.edgeState[e] = AlgoStep::FRONTIER;
                queue.enqueue(v);
            }
            walker = walker->next;
        }
        step.currentVertex = u;
        loadQueue(step, queue);
        record(steps, step, "BFS_VISIT", "Expand " + graph.getVertex(u).label +
               ": follow streets with spare capacity, and reverse residual streets that already carry flow.");
    }
    return reached[sink];
}

void FlowAlgorithms::edmondsKarp(const Graph& graph, int source, int sink, bool decisions, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    int m = graph.getEdgeCount();
    AlgoStep step;
    step.reset(n, m);
    step.setColumns(1, "BFS parent", "", "");
    step.columnIsVertex[0] = true;
    step.outputName = "Augmenting paths (bottleneck)";
    if (!graph.validVertex(source) || !graph.validVertex(sink) || source == sink)
    {
        result.error = "Edmonds-Karp: invalid source or sink";
        return;
    }
    if (!graph.isDirected())
    {
        result.error = "Edmonds-Karp here expects a directed capacity network.";
        record(steps, step, "REJECT", result.error);
        return;
    }
    int flow[Graph::MAX_E];
    for (int e = 0; e < m; e++)
    {
        flow[e] = 0;
    }
    loadFlows(step, flow, m);
    record(steps, step, "START", "All flows start at 0. Each street shows flow / capacity. Find augmenting paths from " +
           graph.getVertex(source).label + " to " + graph.getVertex(sink).label + ".");

    int parentVertex[Graph::MAX_V];
    int parentEdge[Graph::MAX_V];
    int parentDir[Graph::MAX_V];
    bool reached[Graph::MAX_V];
    int total = 0;
    int round = 0;
    while (residualBfs(graph, source, sink, flow, parentVertex, parentEdge, parentDir, reached, step, steps))
    {
        round++;
        int pathEdges[Graph::MAX_V];
        int pathDirs[Graph::MAX_V];
        int pathVertices[Graph::MAX_V + 1];
        int length = 0;
        int bottleneck = Graph::INF;
        int v = sink;
        while (v != source && length < Graph::MAX_V)
        {
            int e = parentEdge[v];
            int dir = parentDir[v];
            int residual = dir == 1 ? graph.getEdge(e).capacity - flow[e] : flow[e];
            if (residual < bottleneck)
            {
                bottleneck = residual;
            }
            pathEdges[length] = e;
            pathDirs[length] = dir;
            length++;
            v = parentVertex[v];
        }
        int vertexCount = 0;
        v = sink;
        pathVertices[vertexCount] = v;
        vertexCount++;
        while (v != source && vertexCount <= Graph::MAX_V)
        {
            v = parentVertex[v];
            pathVertices[vertexCount] = v;
            vertexCount++;
        }
        for (int e = 0; e < m; e++)
        {
            step.edgeState[e] = AlgoStep::UNSEEN;
        }
        for (int x = 0; x < n; x++)
        {
            step.vertexState[x] = AlgoStep::UNSEEN;
        }
        string route = "";
        for (int i = vertexCount - 1; i >= 0; i--)
        {
            route += graph.getVertex(pathVertices[i]).label;
            if (i > 0)
            {
                route += " -> ";
            }
            step.vertexState[pathVertices[i]] = AlgoStep::VISITED;
        }
        bool usesReverse = false;
        for (int i = 0; i < length; i++)
        {
            step.edgeState[pathEdges[i]] = AlgoStep::CURRENT;
            if (pathDirs[i] == -1)
            {
                usesReverse = true;
            }
        }
        step.currentVertex = -1;
        step.currentEdge = -1;
        if (decisions)
        {
            step.decision = "PICK_EDGE";
            step.prompt = "Augmenting path " + to_string(round) + ": " + route + ". Click its BOTTLENECK street (smallest residual capacity).";
            step.hint = "Residual = capacity - flow on a forward street; on a reversed street it is the flow you can cancel.";
            for (int i = 0; i < length; i++)
            {
                int e = pathEdges[i];
                int residual = pathDirs[i] == 1 ? graph.getEdge(e).capacity - flow[e] : flow[e];
                if (residual == bottleneck)
                {
                    step.acceptEdge[e] = true;
                    if (step.expected == -1)
                    {
                        step.expected = e;
                    }
                }
            }
            step.explanation = "The bottleneck residual is " + to_string(bottleneck) + ", so " + to_string(bottleneck) +
                               " units can be pushed along this path.";
            record(steps, step, "DECIDE", "Your move: how much can this escape route carry?");
        }
        string pathText = "Path " + to_string(round) + " found: " + route + " (bottleneck " + to_string(bottleneck) + ")";
        if (usesReverse)
        {
            pathText += ". It cancels flow on a reverse residual street!";
        }
        record(steps, step, "PATH", pathText + ".");

        for (int i = 0; i < length; i++)
        {
            int e = pathEdges[i];
            if (pathDirs[i] == 1)
            {
                flow[e] += bottleneck;
            }
            else
            {
                flow[e] -= bottleneck;
            }
            step.edgeState[e] = AlgoStep::ACCEPTED;
        }
        total += bottleneck;
        loadFlows(step, flow, m);
        step.addOutput(bottleneck);
        step.counterText = "Total flow = " + to_string(total);
        record(steps, step, "AUGMENT", "Push " + to_string(bottleneck) + " unit(s) along the path. Total flow = " +
               to_string(total) + ".");
    }

    for (int e = 0; e < m; e++)
    {
        result.edgeFlow[e] = flow[e];
        step.edgeState[e] = AlgoStep::UNSEEN;
    }
    int cutCapacity = 0;
    for (int v = 0; v < n; v++)
    {
        result.vertexMarked[v] = reached[v];
        step.vertexState[v] = reached[v] ? AlgoStep::GROUP_A : AlgoStep::GROUP_B;
    }
    for (int e = 0; e < m; e++)
    {
        const Edge& edge = graph.getEdge(e);
        if (reached[edge.from] && !reached[edge.to])
        {
            result.edgeChosen[e] = true;
            cutCapacity += edge.capacity;
            step.edgeState[e] = AlgoStep::REJECTED;
        }
    }
    result.totalValue = total;
    result.success = true;
    step.currentVertex = -1;
    step.currentEdge = -1;
    step.counterText = "Max flow = " + to_string(total) + ", min cut = " + to_string(cutCapacity);
    record(steps, step, "MIN_CUT", "No augmenting path is left: maximum flow = " + to_string(total) +
           ". Districts the BFS still reaches (Crimson) form the source side; the red streets crossing to the sink side "
           "form a minimum cut of capacity " + to_string(cutCapacity) + ".");
}
