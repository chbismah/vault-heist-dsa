#include "Validator.h"
#include "UnionFind.h"

void Validator::markReachable(const Graph& graph, int source, int skipVertex, int skipEdge, bool* reached)
{
    int n = graph.getVertexCount();
    for (int v = 0; v < n; v++)
    {
        reached[v] = false;
    }
    if (!graph.validVertex(source) || source == skipVertex)
    {
        return;
    }
    int stack[Graph::MAX_V * 4];
    int top = -1;
    top++;
    stack[top] = source;
    reached[source] = true;
    while (top >= 0)
    {
        int u = stack[top];
        top--;
        AdjNode* walker = graph.getAdjacency(u);
        while (walker != NULL)
        {
            int v = walker->neighbor;
            if (walker->edgeId != skipEdge && v != skipVertex && !reached[v])
            {
                reached[v] = true;
                top++;
                stack[top] = v;
            }
            walker = walker->next;
        }
    }
}

int Validator::countComponents(const Graph& graph, int skipVertex, int skipEdge)
{
    int n = graph.getVertexCount();
    bool done[Graph::MAX_V];
    bool reached[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        done[v] = false;
    }
    int count = 0;
    for (int v = 0; v < n; v++)
    {
        if (v == skipVertex || done[v])
        {
            continue;
        }
        count++;
        markReachable(graph, v, skipVertex, skipEdge, reached);
        for (int x = 0; x < n; x++)
        {
            if (reached[x])
            {
                done[x] = true;
            }
        }
    }
    return count;
}

bool Validator::isReachable(const Graph& graph, int from, int to)
{
    bool reached[Graph::MAX_V];
    markReachable(graph, from, -1, -1, reached);
    return graph.validVertex(to) && reached[to];
}

bool Validator::edgeOnCycle(const Graph& graph, int edgeId)
{
    if (!graph.validEdge(edgeId))
    {
        return false;
    }
    bool reached[Graph::MAX_V];
    const Edge& edge = graph.getEdge(edgeId);
    markReachable(graph, edge.from, -1, edgeId, reached);
    return reached[edge.to];
}

void Validator::checkRepresentations(const Graph& graph, int reportedDegreeSum, ValidationReport& report)
{
    int n = graph.getVertexCount();
    int sum = 0;
    int listEntries = 0;
    for (int v = 0; v < n; v++)
    {
        sum += graph.degree(v);
        AdjNode* walker = graph.getAdjacency(v);
        while (walker != NULL)
        {
            listEntries++;
            walker = walker->next;
        }
    }
    int expected = graph.isDirected() ? graph.getEdgeCount() : 2 * graph.getEdgeCount();
    report.add("Handshake lemma", sum == expected && reportedDegreeSum == expected,
               "sum of degrees = " + to_string(sum) + ", 2E = " + to_string(expected));
    report.add("Adjacency list size", listEntries == expected,
               to_string(listEntries) + " list entries for " + to_string(graph.getEdgeCount()) + " streets");
    bool symmetric = true;
    int ones = 0;
    for (int r = 0; r < n; r++)
    {
        for (int c = 0; c < n; c++)
        {
            ones += graph.matrixValue(r, c);
            if (!graph.isDirected() && graph.matrixValue(r, c) != graph.matrixValue(c, r))
            {
                symmetric = false;
            }
        }
    }
    report.add("Matrix matches list", symmetric && ones == listEntries,
               to_string(ones) + " ones in the " + to_string(n) + "x" + to_string(n) + " matrix");
}

void Validator::checkTraversal(const Graph& graph, int source, const AlgoResult& result, const string& name,
                               ValidationReport& report)
{
    int n = graph.getVertexCount();
    report.add(name + ": starts at source", result.orderCount > 0 && result.order[0] == source,
               "first visited = " + (result.orderCount > 0 ? graph.getVertex(result.order[0]).label : string("none")));
    bool seen[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        seen[v] = false;
    }
    bool once = true;
    for (int i = 0; i < result.orderCount; i++)
    {
        int v = result.order[i];
        if (!graph.validVertex(v) || seen[v])
        {
            once = false;
        }
        else
        {
            seen[v] = true;
        }
    }
    report.add(name + ": each district visited once", once, to_string(result.orderCount) + " visits");
    bool parentsReal = true;
    for (int i = 1; i < result.orderCount; i++)
    {
        int v = result.order[i];
        int e = result.parentEdge[v];
        if (!graph.validEdge(e))
        {
            parentsReal = false;
            continue;
        }
        const Edge& edge = graph.getEdge(e);
        bool joins = (edge.from == result.parent[v] && edge.to == v) || (!edge.directed && edge.to == result.parent[v] && edge.from == v);
        if (!joins)
        {
            parentsReal = false;
        }
    }
    report.add(name + ": parent links are real streets", parentsReal, "checked " + to_string(result.orderCount - 1) + " links");
    bool reached[Graph::MAX_V];
    markReachable(graph, source, -1, -1, reached);
    bool same = true;
    for (int v = 0; v < n; v++)
    {
        if (reached[v] != seen[v])
        {
            same = false;
        }
    }
    report.add(name + ": visits exactly the reachable set", same, "independent reachability check");
}

void Validator::checkComponents(const Graph& graph, const AlgoResult& result, int expectedCount, ValidationReport& report)
{
    int independent = countComponents(graph, -1, -1);
    report.add("Components: independent recount", independent == result.componentCount,
               "algorithm " + to_string(result.componentCount) + ", recount " + to_string(independent));
    report.add("Components: matches reference", result.componentCount == expectedCount,
               "reference = " + to_string(expectedCount));
    bool inside = true;
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        const Edge& edge = graph.getEdge(e);
        if (result.component[edge.from] != result.component[edge.to])
        {
            inside = false;
        }
    }
    report.add("Components: no street crosses components", inside, "every street checked");
}

void Validator::checkCycle(const Graph& graph, const AlgoResult& result, bool expectedCycle, ValidationReport& report)
{
    report.add("Cycle: matches reference", result.flag == expectedCycle,
               string("cycle found = ") + (result.flag ? "yes" : "no"));
    if (result.flag)
    {
        bool linked = result.cycleCount >= 2;
        for (int i = 0; i < result.cycleCount; i++)
        {
            int from = result.cycle[i];
            int to = result.cycle[(i + 1) % result.cycleCount];
            if (graph.findEdge(from, to) == -1)
            {
                linked = false;
            }
        }
        report.add("Cycle: reported loop uses real streets", linked, "length " + to_string(result.cycleCount));
        report.add("Cycle: back street lies on a cycle", edgeOnCycle(graph, result.witnessEdge),
                   "removing it keeps its ends connected");
    }
    else
    {
        int components = countComponents(graph, -1, -1);
        report.add("Cycle: forest property E = V - C", graph.getEdgeCount() == graph.getVertexCount() - components,
                   "E = " + to_string(graph.getEdgeCount()));
    }
}

void Validator::checkShortestPaths(const Graph& graph, int source, int target, const AlgoResult& result, int expectedCost,
                                   ValidationReport& report)
{
    report.add("Dijkstra: no negative weights", !graph.hasNegativeWeight(), "precondition for Dijkstra");
    bool certificate = true;
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        const Edge& edge = graph.getEdge(e);
        if (result.dist[edge.from] < Graph::INF && result.dist[edge.from] + edge.weight < result.dist[edge.to])
        {
            certificate = false;
        }
        if (!edge.directed && result.dist[edge.to] < Graph::INF && result.dist[edge.to] + edge.weight < result.dist[edge.from])
        {
            certificate = false;
        }
    }
    report.add("Shortest path: no street can still relax", certificate, "optimality certificate");
    int sum = 0;
    bool valid = result.dist[target] < Graph::INF;
    int walker = target;
    int guard = 0;
    while (valid && walker != source && guard <= Graph::MAX_V)
    {
        int p = result.parent[walker];
        int e = result.parentEdge[walker];
        if (p == -1 || !graph.validEdge(e))
        {
            valid = false;
            break;
        }
        sum += graph.getEdge(e).weight;
        walker = p;
        guard++;
    }
    report.add("Shortest path: route weight = reported dist", valid && sum == result.dist[target],
               "route weight " + to_string(sum) + ", dist = " + to_string(result.dist[target]));
    report.add("Shortest path: matches reference", result.dist[target] == expectedCost,
               "reference optimal cost = " + to_string(expectedCost));
    bool reached[Graph::MAX_V];
    markReachable(graph, source, -1, -1, reached);
    bool unreachableOk = true;
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        if (!reached[v] && result.dist[v] < Graph::INF)
        {
            unreachableOk = false;
        }
        if (reached[v] && result.dist[v] >= Graph::INF)
        {
            unreachableOk = false;
        }
    }
    report.add("Shortest path: unreachable = infinity", unreachableOk, "independent reachability check");
}

void Validator::checkBellmanFord(const Graph& graph, int source, const AlgoResult& result, bool expectNegativeCycle,
                                 ValidationReport& report)
{
    report.add("Bellman-Ford: negative cycle verdict", result.flag == expectNegativeCycle,
               string("reported = ") + (result.flag ? "negative cycle" : "no negative cycle"));
    if (result.flag)
    {
        int weight = 0;
        bool linked = result.cycleCount >= 2;
        for (int i = 0; i < result.cycleCount; i++)
        {
            int from = result.cycle[i];
            int to = result.cycle[(i + 1) % result.cycleCount];
            int e = graph.findEdge(from, to);
            if (e == -1)
            {
                linked = false;
            }
            else
            {
                weight += graph.getEdge(e).weight;
            }
        }
        report.add("Bellman-Ford: cycle is real and negative", linked && weight < 0, "cycle weight = " + to_string(weight));
        bool reachable = result.cycleCount > 0 && isReachable(graph, source, result.cycle[0]);
        report.add("Bellman-Ford: cycle reachable from source", reachable, "independent reachability check");
        return;
    }
    bool certificate = true;
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        const Edge& edge = graph.getEdge(e);
        if (result.dist[edge.from] < Graph::INF && result.dist[edge.from] + edge.weight < result.dist[edge.to])
        {
            certificate = false;
        }
    }
    report.add("Bellman-Ford: no street can still relax", certificate, "optimality certificate");
    bool pathsOk = true;
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        if (result.dist[v] >= Graph::INF || v == source)
        {
            continue;
        }
        int sum = 0;
        int walker = v;
        int guard = 0;
        while (walker != source && guard <= Graph::MAX_V)
        {
            int e = result.parentEdge[walker];
            if (!graph.validEdge(e))
            {
                pathsOk = false;
                break;
            }
            sum += graph.getEdge(e).weight;
            walker = result.parent[walker];
            guard++;
        }
        if (sum != result.dist[v])
        {
            pathsOk = false;
        }
    }
    report.add("Bellman-Ford: every route weight = dist", pathsOk, "parent chains re-added");
}

void Validator::checkSpanningTree(const Graph& graph, const AlgoResult& result, int otherTotal, int expectedTotal,
                                  const string& name, ValidationReport& report)
{
    int n = graph.getVertexCount();
    int count = 0;
    int sum = 0;
    bool acyclic = true;
    UnionFind sets(n);
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        if (result.edgeChosen[e])
        {
            count++;
            sum += graph.getEdge(e).weight;
            if (!sets.unite(graph.getEdge(e).from, graph.getEdge(e).to))
            {
                acyclic = false;
            }
        }
    }
    report.add(name + ": exactly V-1 streets", count == n - 1, to_string(count) + " streets for " + to_string(n) + " districts");
    report.add(name + ": acyclic", acyclic, "Union-Find found no repeated set");
    report.add(name + ": connected", sets.getSetCount() == 1, to_string(sets.getSetCount()) + " set(s) after joining");
    report.add(name + ": weight matches reference", sum == expectedTotal && sum == result.totalValue,
               "weight " + to_string(sum) + ", reference " + to_string(expectedTotal));
    report.add(name + ": Kruskal and Prim agree", otherTotal == sum,
               "this = " + to_string(sum) + ", other = " + to_string(otherTotal));
}

void Validator::checkTopologicalOrder(const Graph& graph, const AlgoResult& result, bool expectCycle, ValidationReport& report)
{
    int n = graph.getVertexCount();
    report.add("Topological: cycle verdict", result.flag == expectCycle,
               string("reported = ") + (result.flag ? "directed cycle" : "valid order"));
    if (!result.flag)
    {
        int position[Graph::MAX_V];
        for (int v = 0; v < n; v++)
        {
            position[v] = -1;
        }
        bool once = result.orderCount == n;
        for (int i = 0; i < result.orderCount; i++)
        {
            if (position[result.order[i]] != -1)
            {
                once = false;
            }
            position[result.order[i]] = i;
        }
        report.add("Topological: every task exactly once", once, to_string(result.orderCount) + " of " + to_string(n));
        bool forward = true;
        for (int e = 0; e < graph.getEdgeCount(); e++)
        {
            const Edge& edge = graph.getEdge(e);
            if (position[edge.from] == -1 || position[edge.to] == -1 || position[edge.from] > position[edge.to])
            {
                forward = false;
            }
        }
        report.add("Topological: every arrow u->v has u first", forward, "checked " + to_string(graph.getEdgeCount()) + " arrows");
        return;
    }
    bool linked = result.cycleCount >= 2;
    for (int i = 0; i < result.cycleCount; i++)
    {
        int from = result.cycle[i];
        int to = result.cycle[(i + 1) % result.cycleCount];
        if (graph.findEdge(from, to) == -1)
        {
            linked = false;
        }
    }
    report.add("Topological: reported directed cycle is real", linked, "cycle length " + to_string(result.cycleCount));
    report.add("Topological: fewer than V tasks output", result.orderCount < n,
               to_string(result.orderCount) + " of " + to_string(n) + " scheduled");
}

void Validator::checkBipartite(const Graph& graph, const AlgoResult& result, bool expectBipartite, ValidationReport& report)
{
    report.add("Bipartite: verdict matches reference", result.success == expectBipartite,
               string("reported = ") + (result.success ? "bipartite" : "not bipartite"));
    if (result.success)
    {
        bool proper = true;
        for (int e = 0; e < graph.getEdgeCount(); e++)
        {
            const Edge& edge = graph.getEdge(e);
            if (result.color[edge.from] == -1 || result.color[edge.from] == result.color[edge.to])
            {
                proper = false;
            }
        }
        report.add("Bipartite: no street joins equal colours", proper, "checked every conflict street");
        return;
    }
    const Edge& witness = graph.getEdge(result.witnessEdge);
    report.add("Bipartite: conflict street has equal colours", result.color[witness.from] == result.color[witness.to],
               graph.edgeName(result.witnessEdge));
    bool linked = result.cycleCount >= 3;
    for (int i = 0; i < result.cycleCount; i++)
    {
        if (graph.findEdge(result.cycle[i], result.cycle[(i + 1) % result.cycleCount]) == -1)
        {
            linked = false;
        }
    }
    report.add("Bipartite: odd cycle proof", linked && result.cycleCount % 2 == 1,
               "cycle length " + to_string(result.cycleCount));
}

void Validator::checkCuts(const Graph& graph, const AlgoResult& result, ValidationReport& report)
{
    int base = countComponents(graph, -1, -1);
    bool vertexOk = true;
    string cutNames = "";
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        bool really = countComponents(graph, v, -1) > base;
        if (really != result.vertexMarked[v])
        {
            vertexOk = false;
        }
        if (really)
        {
            cutNames += graph.getVertex(v).label + " ";
        }
    }
    report.add("Articulation points: remove-and-recount", vertexOk, "brute force agrees: " + cutNames);
    bool edgeOk = true;
    int bridges = 0;
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        bool really = countComponents(graph, -1, e) > base;
        if (really != result.edgeChosen[e])
        {
            edgeOk = false;
        }
        if (really)
        {
            bridges++;
        }
    }
    report.add("Bridges: remove-and-recount", edgeOk, "brute force finds " + to_string(bridges) + " bridge(s)");
}

void Validator::checkFlow(const Graph& graph, int source, int sink, const AlgoResult& result, int expectedFlow,
                          ValidationReport& report)
{
    int n = graph.getVertexCount();
    bool capacityOk = true;
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        if (result.edgeFlow[e] < 0 || result.edgeFlow[e] > graph.getEdge(e).capacity)
        {
            capacityOk = false;
        }
    }
    report.add("Flow: 0 <= flow <= capacity", capacityOk, "every street checked");
    bool conservation = true;
    int sourceNet = 0;
    for (int v = 0; v < n; v++)
    {
        int in = 0;
        int out = 0;
        for (int e = 0; e < graph.getEdgeCount(); e++)
        {
            if (graph.getEdge(e).to == v)
            {
                in += result.edgeFlow[e];
            }
            if (graph.getEdge(e).from == v)
            {
                out += result.edgeFlow[e];
            }
        }
        if (v == source)
        {
            sourceNet = out - in;
        }
        else if (v != sink && in != out)
        {
            conservation = false;
        }
    }
    report.add("Flow: conservation at every inner district", conservation, "flow in = flow out");
    report.add("Flow: value leaving the source", sourceNet == result.totalValue,
               "net out of source = " + to_string(sourceNet));
    int cut = 0;
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        const Edge& edge = graph.getEdge(e);
        if (result.vertexMarked[edge.from] && !result.vertexMarked[edge.to])
        {
            cut += edge.capacity;
        }
    }
    report.add("Flow: max-flow = min-cut", result.vertexMarked[source] && !result.vertexMarked[sink] && cut == result.totalValue,
               "cut capacity = " + to_string(cut) + ", flow = " + to_string(result.totalValue));
    report.add("Flow: matches reference", result.totalValue == expectedFlow, "reference max flow = " + to_string(expectedFlow));
}

void Validator::checkRoute(const Graph& graph, const int* route, int length, int source, int target, int bestCost,
                           ValidationReport& report)
{
    bool ends = length > 0 && route[0] == source && route[length - 1] == target;
    report.add("Escape route: from source to target", ends, to_string(length) + " districts on the route");
    bool linked = true;
    int cost = 0;
    for (int i = 0; i + 1 < length; i++)
    {
        int e = graph.findEdge(route[i], route[i + 1]);
        if (e == -1)
        {
            linked = false;
        }
        else
        {
            cost += graph.getEdge(e).weight;
        }
    }
    report.add("Escape route: every hop is a real street", linked, "route cost = " + to_string(cost));
    report.add("Escape route: compared with Dijkstra", cost >= bestCost,
               "your cost " + to_string(cost) + " vs optimal " + to_string(bestCost));
}
