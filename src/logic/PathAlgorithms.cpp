#include "PathAlgorithms.h"

void PathAlgorithms::record(StepList* steps, AlgoStep& step, const string& action, const string& message)
{
    step.action = action;
    step.message = message;
    if (steps != NULL)
    {
        steps->add(step);
    }
    step.clearDecision();
}

void PathAlgorithms::loadHeap(AlgoStep& step, const MinHeap& heap)
{
    step.clearItems("Min-heap array (dist, district)", false, true);
    for (int i = 0; i < heap.size(); i++)
    {
        step.addItem(heap.valueAt(i), heap.keyAt(i));
    }
}

void PathAlgorithms::loadDistances(AlgoStep& step, const AlgoResult& result, int vertexCount)
{
    for (int v = 0; v < vertexCount; v++)
    {
        if (result.dist[v] >= Graph::INF)
        {
            step.column[0][v] = Graph::INF;
        }
        else
        {
            step.column[0][v] = result.dist[v];
        }
        if (result.parent[v] == -1)
        {
            step.column[1][v] = AlgoStep::NO_VALUE;
        }
        else
        {
            step.column[1][v] = result.parent[v];
        }
    }
}

string PathAlgorithms::distText(int value)
{
    if (value >= Graph::INF)
    {
        return "inf";
    }
    return to_string(value);
}

void PathAlgorithms::dijkstra(const Graph& graph, int source, const IntList* preferred, bool decisions,
                              AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    AlgoStep step;
    step.reset(n, graph.getEdgeCount());
    step.setColumns(2, "dist", "parent", "");
    step.columnIsVertex[1] = true;
    step.outputName = "Settled order";
    if (!graph.validVertex(source))
    {
        result.error = "Dijkstra: source vertex does not exist";
        return;
    }
    if (graph.hasNegativeWeight())
    {
        result.error = "Dijkstra rejected: the graph has a negative edge weight. Use Bellman-Ford instead.";
        record(steps, step, "REJECT", result.error);
        return;
    }
    bool settled[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        settled[v] = false;
    }
    MinHeap heap(graph.getEdgeCount() * 2 + 4);
    result.dist[source] = 0;
    heap.push(0, source, -1);
    step.vertexState[source] = AlgoStep::FRONTIER;
    loadDistances(step, result, n);
    loadHeap(step, heap);
    record(steps, step, "START", "dist[" + graph.getVertex(source).label +
           "] = 0, every other district = infinity. Push (0, " + graph.getVertex(source).label + ") into the min-heap.");

    int settleIndex = 0;
    while (true)
    {
        int minDist = Graph::INF;
        int expected = -1;
        int candidates = 0;
        for (int v = 0; v < n; v++)
        {
            if (!settled[v] && result.dist[v] < Graph::INF)
            {
                candidates++;
                if (result.dist[v] < minDist)
                {
                    minDist = result.dist[v];
                    expected = v;
                }
            }
        }
        if (expected == -1)
        {
            break;
        }
        int chosen = expected;
        if (preferred != NULL && settleIndex < preferred->size())
        {
            int wanted = preferred->get(settleIndex);
            if (graph.validVertex(wanted) && !settled[wanted] && result.dist[wanted] == minDist)
            {
                chosen = wanted;
            }
        }
        if (decisions && candidates >= 2)
        {
            step.decision = "PICK_VERTEX";
            step.prompt = "Settle the next district: click the UNSETTLED district with the smallest tentative distance.";
            step.hint = "Compare the dist column for every blue (frontier) district. The heap's top holds the smallest.";
            for (int v = 0; v < n; v++)
            {
                if (!settled[v] && result.dist[v] == minDist)
                {
                    step.acceptVertex[v] = true;
                }
            }
            step.expected = expected;
            step.explanation = graph.getVertex(expected).label + " has the smallest tentative distance (" +
                               to_string(minDist) + ").";
            step.currentVertex = -1;
            step.currentEdge = -1;
            record(steps, step, "DECIDE", "Your move: which district gets settled next?");
        }
        if (chosen == expected)
        {
            int key = 0;
            int value = -1;
            int tag = -1;
            while (heap.popMin(key, value, tag))
            {
                if (!settled[value] && key == result.dist[value])
                {
                    break;
                }
                loadHeap(step, heap);
                record(steps, step, "STALE", "Heap top (" + to_string(key) + ", " + graph.getVertex(value).label +
                       ") is out of date - pop it and ignore it (lazy deletion).");
            }
        }
        int u = chosen;
        settled[u] = true;
        result.order[result.orderCount] = u;
        result.orderCount++;
        step.addOutput(u);
        step.currentVertex = u;
        step.currentEdge = result.parentEdge[u];
        step.vertexState[u] = AlgoStep::CURRENT;
        if (result.parentEdge[u] != -1)
        {
            step.edgeState[result.parentEdge[u]] = AlgoStep::ACCEPTED;
        }
        loadHeap(step, heap);
        record(steps, step, "SETTLE", "Settle " + graph.getVertex(u).label + " with final distance " +
               to_string(result.dist[u]) + ". Now relax its streets.");

        AdjNode* walker = graph.getAdjacency(u);
        while (walker != NULL)
        {
            int v = walker->neighbor;
            int e = walker->edgeId;
            if (!settled[v])
            {
                int newDist = result.dist[u] + graph.getEdge(e).weight;
                step.currentEdge = e;
                if (newDist < result.dist[v])
                {
                    string oldText = distText(result.dist[v]);
                    result.dist[v] = newDist;
                    result.parent[v] = u;
                    result.parentEdge[v] = e;
                    heap.push(newDist, v, e);
                    step.vertexState[v] = AlgoStep::FRONTIER;
                    loadDistances(step, result, n);
                    loadHeap(step, heap);
                    record(steps, step, "RELAX", "Relax " + graph.edgeName(e) + ": " + to_string(result.dist[u]) + " + " +
                           to_string(graph.getEdge(e).weight) + " = " + to_string(newDist) + " < " + oldText +
                           ", so dist[" + graph.getVertex(v).label + "] = " + to_string(newDist) + ".");
                }
                else
                {
                    record(steps, step, "NO_RELAX", "Check " + graph.edgeName(e) + ": " + to_string(result.dist[u]) +
                           " + " + to_string(graph.getEdge(e).weight) + " = " + to_string(newDist) + " is not better than " +
                           distText(result.dist[v]) + ". Keep it.");
                }
            }
            walker = walker->next;
        }
        step.vertexState[u] = AlgoStep::VISITED;
        settleIndex++;
    }
    for (int v = 0; v < n; v++)
    {
        if (result.dist[v] >= Graph::INF)
        {
            step.vertexState[v] = AlgoStep::REJECTED;
        }
    }
    step.currentVertex = -1;
    step.currentEdge = -1;
    step.counterText = "Settled " + to_string(result.orderCount) + " of " + to_string(n);
    loadDistances(step, result, n);
    loadHeap(step, heap);
    int key = 0;
    int value = -1;
    int tag = -1;
    while (heap.popMin(key, value, tag))
    {
    }
    loadHeap(step, heap);
    record(steps, step, "COMPLETE", "No unsettled district has a finite distance left (old heap entries are discarded). "
           "Every reachable district is settled; red districts are unreachable (dist = infinity).");
    result.success = true;
}

void PathAlgorithms::bellmanFord(const Graph& graph, int source, bool passDecisions, bool checkDecision,
                                 AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    int m = graph.getEdgeCount();
    AlgoStep step;
    step.reset(n, m);
    step.setColumns(2, "dist", "parent", "");
    step.columnIsVertex[1] = true;
    if (!graph.validVertex(source))
    {
        result.error = "Bellman-Ford: source vertex does not exist";
        return;
    }
    if (!graph.isDirected())
    {
        result.error = "Bellman-Ford here works on directed streets (an undirected negative street is already a negative cycle).";
        record(steps, step, "REJECT", result.error);
        return;
    }
    result.dist[source] = 0;
    step.vertexState[source] = AlgoStep::CURRENT;
    loadDistances(step, result, n);
    record(steps, step, "START", "dist[" + graph.getVertex(source).label + "] = 0. Relax every street in id order, up to V-1 = " +
           to_string(n - 1) + " passes.");

    int pass = 1;
    for (pass = 1; pass <= n - 1; pass++)
    {
        bool changed = false;
        step.counterText = "Pass " + to_string(pass) + " of " + to_string(n - 1);
        for (int e = 0; e < m; e++)
        {
            const Edge& edge = graph.getEdge(e);
            int u = edge.from;
            int v = edge.to;
            step.currentEdge = e;
            step.currentVertex = u;
            if (result.dist[u] >= Graph::INF)
            {
                record(steps, step, "SKIP", "Street " + graph.edgeName(e) + ": dist[" + graph.getVertex(u).label +
                       "] is still infinity, so it cannot help yet.");
                continue;
            }
            int newDist = result.dist[u] + edge.weight;
            bool improves = newDist < result.dist[v];
            if (passDecisions && pass == 1)
            {
                step.decision = "CHOICE";
                step.prompt = "Street " + graph.edgeName(e) + " (toll " + to_string(edge.weight) + "): dist[" +
                              graph.getVertex(u).label + "] + toll = " + to_string(newDist) + ", dist[" +
                              graph.getVertex(v).label + "] = " + distText(result.dist[v]) + ". Relax it?";
                step.hint = "Relax only when dist[u] + weight is STRICTLY smaller than dist[v]. Negative tolls are allowed here.";
                step.options[0] = "Relax - it improves dist";
                step.options[1] = "Skip - no improvement";
                step.optionCount = 2;
                if (improves)
                {
                    step.correctOption = 0;
                }
                else
                {
                    step.correctOption = 1;
                }
                step.expected = step.correctOption;
                step.explanation = to_string(newDist) + (improves ? " < " : " >= ") + distText(result.dist[v]) + ".";
                record(steps, step, "DECIDE", "Your move: relax or skip this street?");
            }
            if (improves)
            {
                string oldText = distText(result.dist[v]);
                result.dist[v] = newDist;
                result.parent[v] = u;
                result.parentEdge[v] = e;
                changed = true;
                step.edgeState[e] = AlgoStep::VISITED;
                step.vertexState[v] = AlgoStep::FRONTIER;
                loadDistances(step, result, n);
                record(steps, step, "RELAX", "Relax " + graph.edgeName(e) + ": " + oldText + " -> " + to_string(newDist) + ".");
            }
            else
            {
                record(steps, step, "NO_RELAX", "Street " + graph.edgeName(e) + ": " + to_string(newDist) +
                       " is not smaller than " + distText(result.dist[v]) + ".");
            }
        }
        if (!changed)
        {
            step.currentEdge = -1;
            record(steps, step, "EARLY_STOP", "Nothing changed in pass " + to_string(pass) + ": distances are stable, stop early.");
            break;
        }
    }

    bool relaxable[Graph::MAX_E];
    int relaxableCount = 0;
    for (int e = 0; e < m; e++)
    {
        const Edge& edge = graph.getEdge(e);
        relaxable[e] = false;
        if (result.dist[edge.from] < Graph::INF && result.dist[edge.from] + edge.weight < result.dist[edge.to])
        {
            relaxable[e] = true;
            relaxableCount++;
        }
    }
    step.currentEdge = -1;
    step.currentVertex = -1;
    step.counterText = "Check pass (pass " + to_string(n) + ")";
    if (checkDecision)
    {
        if (relaxableCount > 0)
        {
            step.decision = "PICK_EDGE";
            step.prompt = "Check pass: after V-1 passes, click a street that can STILL be relaxed.";
            step.hint = "Look for a street where dist[from] + toll is still smaller than dist[to].";
            for (int e = 0; e < m; e++)
            {
                step.acceptEdge[e] = relaxable[e];
            }
            step.explanation = "Any street that still relaxes after V-1 passes proves a reachable negative cycle.";
        }
        else
        {
            step.decision = "CHOICE";
            step.prompt = "Check pass: can any street still be relaxed after the passes?";
            step.hint = "Test every street once more: is dist[from] + toll < dist[to] anywhere?";
            step.options[0] = "No - no reachable negative cycle";
            step.options[1] = "Yes - a negative cycle exists";
            step.optionCount = 2;
            step.correctOption = 0;
            step.explanation = "No street improves any more, so the distances are final shortest paths.";
        }
        record(steps, step, "DECIDE", "Your move: run the V-th (check) pass in your head.");
    }

    if (relaxableCount == 0)
    {
        for (int v = 0; v < n; v++)
        {
            if (result.dist[v] >= Graph::INF)
            {
                step.vertexState[v] = AlgoStep::UNSEEN;
            }
            else
            {
                step.vertexState[v] = AlgoStep::VISITED;
            }
            if (result.parentEdge[v] != -1)
            {
                step.edgeState[result.parentEdge[v]] = AlgoStep::ACCEPTED;
            }
        }
        record(steps, step, "COMPLETE", "Check pass finished: no street relaxes, so there is no negative cycle reachable from " +
               graph.getVertex(source).label + ". Green streets form the shortest-path tree.");
        result.success = true;
        return;
    }

    int last = -1;
    for (int e = 0; e < m; e++)
    {
        const Edge& edge = graph.getEdge(e);
        if (result.dist[edge.from] < Graph::INF && result.dist[edge.from] + edge.weight < result.dist[edge.to])
        {
            result.dist[edge.to] = result.dist[edge.from] + edge.weight;
            result.parent[edge.to] = edge.from;
            result.parentEdge[edge.to] = e;
            last = edge.to;
            if (result.witnessEdge == -1)
            {
                result.witnessEdge = e;
            }
            step.edgeState[e] = AlgoStep::CURRENT;
        }
    }
    loadDistances(step, result, n);
    record(steps, step, "STILL_RELAXES", "Check pass: " + to_string(relaxableCount) +
           " street(s) still relax after V-1 passes. A negative cycle is reachable!");

    int x = last;
    for (int i = 0; i < n && x != -1; i++)
    {
        x = result.parent[x];
    }
    result.flag = true;
    result.success = true;
    if (x == -1)
    {
        return;
    }
    int temp[Graph::MAX_V + 1];
    int count = 0;
    int y = x;
    do
    {
        temp[count] = y;
        count++;
        y = result.parent[y];
    } while (y != x && y != -1 && count < Graph::MAX_V);
    result.cycleCount = 0;
    for (int i = count - 1; i >= 0; i--)
    {
        result.cycle[result.cycleCount] = temp[i];
        result.cycleCount++;
    }
    int cycleWeight = 0;
    for (int e = 0; e < m; e++)
    {
        step.edgeState[e] = AlgoStep::UNSEEN;
    }
    for (int i = 0; i < result.cycleCount; i++)
    {
        int from = result.cycle[i];
        int to = result.cycle[(i + 1) % result.cycleCount];
        int e = result.parentEdge[to];
        if (e != -1 && graph.getEdge(e).from == from)
        {
            step.edgeState[e] = AlgoStep::REJECTED;
            result.edgeChosen[e] = true;
            cycleWeight += graph.getEdge(e).weight;
        }
        step.vertexState[from] = AlgoStep::REJECTED;
    }
    result.totalValue = cycleWeight;
    string names = "";
    for (int i = 0; i < result.cycleCount; i++)
    {
        names += graph.getVertex(result.cycle[i]).label + " -> ";
    }
    if (result.cycleCount > 0)
    {
        names += graph.getVertex(result.cycle[0]).label;
    }
    step.counterText = "Cycle weight = " + to_string(cycleWeight);
    record(steps, step, "NEGATIVE_CYCLE", "Follow parent links back V times to land on the loop: " + names +
           " (total toll " + to_string(cycleWeight) + "). Shortest routes are undefined here!");
}

int PathAlgorithms::buildPath(const AlgoResult& result, int source, int target, int* path, int maxLength)
{
    if (target < 0 || target >= Graph::MAX_V || result.dist[target] >= Graph::INF)
    {
        return 0;
    }
    int reversed[Graph::MAX_V];
    int count = 0;
    int walker = target;
    while (walker != -1 && count < Graph::MAX_V)
    {
        reversed[count] = walker;
        count++;
        if (walker == source)
        {
            break;
        }
        walker = result.parent[walker];
    }
    if (reversed[count - 1] != source || count > maxLength)
    {
        return 0;
    }
    for (int i = 0; i < count; i++)
    {
        path[i] = reversed[count - 1 - i];
    }
    return count;
}
