#include "SpanningTreeAlgorithms.h"

void SpanningTreeAlgorithms::record(StepList* steps, AlgoStep& step, const string& action, const string& message)
{
    step.action = action;
    step.message = message;
    if (steps != NULL)
    {
        steps->add(step);
    }
    step.clearDecision();
}

void SpanningTreeAlgorithms::loadUnionFind(AlgoStep& step, UnionFind& sets, int vertexCount)
{
    for (int v = 0; v < vertexCount; v++)
    {
        step.column[0][v] = sets.find(v);
        step.column[1][v] = sets.getParent(v);
    }
}

void SpanningTreeAlgorithms::loadRemaining(AlgoStep& step, const Graph& graph, const int* sorted, int from, int count)
{
    step.clearItems("Sorted streets still to process", true, true);
    for (int i = from; i < count; i++)
    {
        step.addItem(sorted[i], graph.getEdge(sorted[i]).weight);
    }
}

void SpanningTreeAlgorithms::loadHeap(AlgoStep& step, const MinHeap& heap)
{
    step.clearItems("Min-heap array (weight, street)", true, true);
    for (int i = 0; i < heap.size(); i++)
    {
        step.addItem(heap.tagAt(i), heap.keyAt(i));
    }
}

void SpanningTreeAlgorithms::sortEdgesByWeight(const Graph& graph, int* sorted)
{
    int m = graph.getEdgeCount();
    for (int i = 0; i < m; i++)
    {
        sorted[i] = i;
    }
    for (int i = 1; i < m; i++)
    {
        int current = sorted[i];
        int j = i - 1;
        while (j >= 0)
        {
            int wj = graph.getEdge(sorted[j]).weight;
            int wc = graph.getEdge(current).weight;
            if (wj > wc || (wj == wc && sorted[j] > current))
            {
                sorted[j + 1] = sorted[j];
                j--;
            }
            else
            {
                break;
            }
        }
        sorted[j + 1] = current;
    }
}

void SpanningTreeAlgorithms::kruskal(const Graph& graph, bool decisions, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    int m = graph.getEdgeCount();
    AlgoStep step;
    step.reset(n, m);
    step.setColumns(2, "set root", "uf parent", "");
    step.columnIsVertex[0] = true;
    step.columnIsVertex[1] = true;
    step.outputName = "Tunnel (MST) streets";
    step.outputIsEdges = true;
    if (n == 0)
    {
        result.error = "Kruskal: empty graph";
        return;
    }
    int sorted[Graph::MAX_E];
    sortEdgesByWeight(graph, sorted);
    for (int i = 0; i < m; i++)
    {
        result.edgeOrder[i] = sorted[i];
    }
    result.edgeOrderCount = m;
    UnionFind sets(n);
    loadUnionFind(step, sets, n);
    loadRemaining(step, graph, sorted, 0, m);
    record(steps, step, "START", "Sort all " + to_string(m) + " streets by weight (insertion sort, ties by id). "
           "Every district starts in its own Union-Find set.");

    int accepted = 0;
    int total = 0;
    for (int k = 0; k < m; k++)
    {
        int e = sorted[k];
        const Edge& edge = graph.getEdge(e);
        if (accepted == n - 1)
        {
            loadRemaining(step, graph, sorted, k, m);
            step.currentEdge = -1;
            record(steps, step, "STOP", "The tunnel already has V-1 = " + to_string(n - 1) +
                   " streets, so the remaining streets are not needed.");
            break;
        }
        int rootA = sets.find(edge.from);
        int rootB = sets.find(edge.to);
        bool joins = rootA != rootB;
        step.currentEdge = e;
        step.edgeState[e] = AlgoStep::CURRENT;
        loadUnionFind(step, sets, n);
        loadRemaining(step, graph, sorted, k, m);
        if (decisions)
        {
            step.decision = "CHOICE";
            step.prompt = "Next cheapest street: " + graph.edgeName(e) + " (weight " + to_string(edge.weight) +
                          "). Accept it into the tunnel or reject it?";
            step.hint = "Accept only if its two districts are in DIFFERENT sets (different set roots in the table).";
            step.options[0] = "Accept - joins two different groups";
            step.options[1] = "Reject - would close a cycle";
            step.optionCount = 2;
            step.correctOption = joins ? 0 : 1;
            step.expected = step.correctOption;
            step.explanation = "find(" + graph.getVertex(edge.from).label + ") = " + graph.getVertex(rootA).label +
                               ", find(" + graph.getVertex(edge.to).label + ") = " + graph.getVertex(rootB).label + ".";
            record(steps, step, "DECIDE", "Your move: accept or reject " + graph.edgeName(e) + "?");
        }
        else
        {
            record(steps, step, "CONSIDER", "Consider " + graph.edgeName(e) + " (weight " + to_string(edge.weight) + ").");
        }
        if (joins)
        {
            sets.unite(edge.from, edge.to);
            accepted++;
            total += edge.weight;
            result.edgeChosen[e] = true;
            step.edgeState[e] = AlgoStep::ACCEPTED;
            step.vertexState[edge.from] = AlgoStep::VISITED;
            step.vertexState[edge.to] = AlgoStep::VISITED;
            step.addOutput(e);
            step.counterText = "Tunnel weight = " + to_string(total) + "  (" + to_string(accepted) + "/" + to_string(n - 1) + " streets)";
            loadUnionFind(step, sets, n);
            loadRemaining(step, graph, sorted, k + 1, m);
            record(steps, step, "ACCEPT", "Accept " + graph.edgeName(e) + ": it joins two different sets. Union them.");
        }
        else
        {
            step.edgeState[e] = AlgoStep::REJECTED;
            loadRemaining(step, graph, sorted, k + 1, m);
            record(steps, step, "REJECT", "Reject " + graph.edgeName(e) + ": both ends already share the root " +
                   graph.getVertex(rootA).label + ", so it would close a cycle.");
        }
    }
    result.totalValue = total;
    result.componentCount = sets.getSetCount();
    step.currentEdge = -1;
    if (accepted == n - 1)
    {
        result.success = true;
        record(steps, step, "COMPLETE", "Minimum spanning tree complete: " + to_string(accepted) + " streets, total weight " +
               to_string(total) + ".");
    }
    else
    {
        result.success = false;
        result.error = "Graph is disconnected: Kruskal built a minimum spanning forest.";
        record(steps, step, "COMPLETE", "The city is disconnected: this is a minimum spanning FOREST with " +
               to_string(sets.getSetCount()) + " trees (weight " + to_string(total) + ").");
    }
}

void SpanningTreeAlgorithms::prim(const Graph& graph, int start, const IntList* preferred, bool decisions,
                                  AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    int m = graph.getEdgeCount();
    AlgoStep step;
    step.reset(n, m);
    step.setColumns(2, "key", "via", "");
    step.columnIsVertex[1] = true;
    step.outputName = "Power lines (MST) chosen";
    step.outputIsEdges = true;
    if (!graph.validVertex(start))
    {
        result.error = "Prim: start vertex does not exist";
        return;
    }
    bool inTree[Graph::MAX_V];
    int key[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        inTree[v] = false;
        key[v] = Graph::INF;
    }
    MinHeap heap(m * 2 + 4);
    int treeCount = 0;
    int total = 0;
    int pickIndex = 0;
    int root = start;

    while (treeCount < n)
    {
        if (root != -1)
        {
            inTree[root] = true;
            treeCount++;
            key[root] = 0;
            step.vertexState[root] = AlgoStep::ACCEPTED;
            step.column[0][root] = 0;
            AdjNode* walker = graph.getAdjacency(root);
            while (walker != NULL)
            {
                if (!inTree[walker->neighbor])
                {
                    int w = graph.getEdge(walker->edgeId).weight;
                    heap.push(w, walker->neighbor, walker->edgeId);
                    if (w < key[walker->neighbor])
                    {
                        key[walker->neighbor] = w;
                        step.column[0][walker->neighbor] = w;
                        step.column[1][walker->neighbor] = root;
                    }
                    step.vertexState[walker->neighbor] = AlgoStep::FRONTIER;
                }
                walker = walker->next;
            }
            loadHeap(step, heap);
            if (treeCount == 1)
            {
                record(steps, step, "START", "Power plant at " + graph.getVertex(root).label +
                       ". Push all its streets into the min-heap.");
            }
            else
            {
                record(steps, step, "NEW_TREE", "No street crosses to the rest of the city: start a new tree at " +
                       graph.getVertex(root).label + " (spanning forest).");
            }
            root = -1;
            continue;
        }
        int minWeight = Graph::INF;
        int expected = -1;
        int expectedOutside = Graph::INF;
        int crossingCount = 0;
        for (int e = 0; e < m; e++)
        {
            const Edge& edge = graph.getEdge(e);
            if (inTree[edge.from] != inTree[edge.to])
            {
                crossingCount++;
                int outside = inTree[edge.from] ? edge.to : edge.from;
                step.edgeState[e] = AlgoStep::FRONTIER;
                if (edge.weight < minWeight || (edge.weight == minWeight && outside < expectedOutside) ||
                    (edge.weight == minWeight && outside == expectedOutside && e < expected))
                {
                    minWeight = edge.weight;
                    expected = e;
                    expectedOutside = outside;
                }
            }
            else if (step.edgeState[e] == AlgoStep::FRONTIER)
            {
                step.edgeState[e] = AlgoStep::REJECTED;
            }
        }
        if (expected == -1)
        {
            for (int v = 0; v < n; v++)
            {
                if (!inTree[v])
                {
                    root = v;
                    break;
                }
            }
            continue;
        }
        int chosen = expected;
        if (preferred != NULL && pickIndex < preferred->size())
        {
            int wanted = preferred->get(pickIndex);
            if (graph.validEdge(wanted))
            {
                const Edge& w = graph.getEdge(wanted);
                if (inTree[w.from] != inTree[w.to] && w.weight == minWeight)
                {
                    chosen = wanted;
                }
            }
        }
        step.currentEdge = -1;
        if (decisions && crossingCount >= 2)
        {
            step.decision = "PICK_EDGE";
            step.prompt = "Click the CHEAPEST street that crosses from the powered tree to an unpowered district.";
            step.hint = "Blue dashed streets cross the cut. Compare their weights (the heap top is the cheapest).";
            for (int e = 0; e < m; e++)
            {
                const Edge& edge = graph.getEdge(e);
                if (inTree[edge.from] != inTree[edge.to] && edge.weight == minWeight)
                {
                    step.acceptEdge[e] = true;
                }
            }
            step.expected = expected;
            step.explanation = graph.edgeName(expected) + " is the cheapest crossing street (weight " + to_string(minWeight) + ").";
            loadHeap(step, heap);
            record(steps, step, "DECIDE", "Your move: grow the power grid by one street.");
        }
        if (chosen == expected)
        {
            int k = 0;
            int value = -1;
            int tag = -1;
            while (heap.popMin(k, value, tag))
            {
                const Edge& popped = graph.getEdge(tag);
                if (inTree[popped.from] != inTree[popped.to])
                {
                    break;
                }
                loadHeap(step, heap);
                record(steps, step, "STALE", "Heap top " + graph.edgeName(tag) + " now has both ends powered - discard it.");
            }
        }
        const Edge& edge = graph.getEdge(chosen);
        int newVertex = inTree[edge.from] ? edge.to : edge.from;
        int oldVertex = inTree[edge.from] ? edge.from : edge.to;
        inTree[newVertex] = true;
        treeCount++;
        pickIndex++;
        total += edge.weight;
        result.edgeChosen[chosen] = true;
        result.parent[newVertex] = oldVertex;
        result.parentEdge[newVertex] = chosen;
        result.order[result.orderCount] = newVertex;
        result.orderCount++;
        step.edgeState[chosen] = AlgoStep::ACCEPTED;
        step.vertexState[newVertex] = AlgoStep::ACCEPTED;
        step.currentEdge = chosen;
        step.currentVertex = newVertex;
        step.column[0][newVertex] = edge.weight;
        step.column[1][newVertex] = oldVertex;
        step.addOutput(chosen);
        step.counterText = "Grid weight = " + to_string(total) + "  (" + to_string(treeCount) + "/" + to_string(n) + " powered)";

        AdjNode* walker = graph.getAdjacency(newVertex);
        while (walker != NULL)
        {
            int x = walker->neighbor;
            if (!inTree[x])
            {
                int w = graph.getEdge(walker->edgeId).weight;
                heap.push(w, x, walker->edgeId);
                if (w < key[x])
                {
                    key[x] = w;
                    step.column[0][x] = w;
                    step.column[1][x] = newVertex;
                }
                step.vertexState[x] = AlgoStep::FRONTIER;
            }
            walker = walker->next;
        }
        for (int e = 0; e < m; e++)
        {
            const Edge& other = graph.getEdge(e);
            if (step.edgeState[e] == AlgoStep::FRONTIER && inTree[other.from] && inTree[other.to])
            {
                step.edgeState[e] = AlgoStep::UNSEEN;
            }
        }
        loadHeap(step, heap);
        record(steps, step, "ADD", "Add " + graph.edgeName(chosen) + " (weight " + to_string(edge.weight) + "): " +
               graph.getVertex(newVertex).label + " is now powered. Push its streets into the heap.");
    }
    for (int e = 0; e < m; e++)
    {
        if (step.edgeState[e] != AlgoStep::ACCEPTED)
        {
            step.edgeState[e] = AlgoStep::UNSEEN;
        }
    }
    step.currentEdge = -1;
    step.currentVertex = -1;
    result.totalValue = total;
    result.success = result.orderCount == n - 1;
    if (!result.success)
    {
        result.error = "Graph is disconnected: Prim built a minimum spanning forest.";
    }
    loadHeap(step, heap);
    record(steps, step, "COMPLETE", "Every district is powered. Minimum spanning tree weight = " + to_string(total) + ".");
}
