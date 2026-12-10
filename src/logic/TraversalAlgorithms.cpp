#include "TraversalAlgorithms.h"

void TraversalAlgorithms::record(StepList* steps, AlgoStep& step, const string& action, const string& message)
{
    step.action = action;
    step.message = message;
    if (steps != NULL)
    {
        steps->add(step);
    }
    step.clearDecision();
}

void TraversalAlgorithms::loadQueue(AlgoStep& step, const IntQueue& queue, const string& name)
{
    step.clearItems(name, false, false);
    for (int i = 0; i < queue.size(); i++)
    {
        step.addItem(queue.itemAt(i), 0);
    }
}

void TraversalAlgorithms::loadStack(AlgoStep& step, const IntStack& stack)
{
    step.clearItems("Stack (bottom -> top)", false, false);
    for (int i = 0; i < stack.size(); i++)
    {
        step.addItem(stack.itemAt(i), 0);
    }
}

int TraversalAlgorithms::distinctUnvisitedInStack(const IntStack& stack, const bool* visited, int vertexCount)
{
    bool seen[Graph::MAX_V];
    for (int i = 0; i < vertexCount; i++)
    {
        seen[i] = false;
    }
    int count = 0;
    for (int i = 0; i < stack.size(); i++)
    {
        int v = stack.itemAt(i);
        if (!visited[v] && !seen[v])
        {
            seen[v] = true;
            count++;
        }
    }
    return count;
}

void TraversalAlgorithms::buildRepresentations(const Graph& graph, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    int m = graph.getEdgeCount();
    AlgoStep step;
    step.reset(n, m);
    step.setColumns(1, "degree", "", "");
    for (int v = 0; v < n; v++)
    {
        step.column[0][v] = 0;
    }
    step.outputName = "Edge list (from, to, weight)";
    step.outputIsEdges = true;
    record(steps, step, "START", "Intel received: " + to_string(n) + " districts and " + to_string(m) +
           " streets. We will copy every street into all three representations.");

    int degreeCount[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        degreeCount[v] = 0;
    }
    for (int e = 0; e < m; e++)
    {
        const Edge& edge = graph.getEdge(e);
        step.currentEdge = e;
        for (int v = 0; v < n; v++)
        {
            if (step.vertexState[v] == AlgoStep::CURRENT)
            {
                step.vertexState[v] = AlgoStep::VISITED;
            }
        }
        step.vertexState[edge.from] = AlgoStep::CURRENT;
        step.vertexState[edge.to] = AlgoStep::CURRENT;
        step.edgeState[e] = AlgoStep::ACCEPTED;
        degreeCount[edge.from]++;
        if (!graph.isDirected())
        {
            degreeCount[edge.to]++;
        }
        for (int v = 0; v < n; v++)
        {
            step.column[0][v] = degreeCount[v];
        }
        step.addOutput(e);
        string from = graph.getVertex(edge.from).label;
        string to = graph.getVertex(edge.to).label;
        string text = "Street #" + to_string(e) + " (" + from + ", " + to + ", " + to_string(edge.weight) +
                      "): append " + to + " to list[" + from + "]";
        if (!graph.isDirected())
        {
            text += " and " + from + " to list[" + to + "]; matrix[" + from + "][" + to + "] = matrix[" + to +
                    "][" + from + "] = 1.";
        }
        else
        {
            text += "; matrix[" + from + "][" + to + "] = 1.";
        }
        record(steps, step, "ADD_EDGE", text);
    }
    for (int v = 0; v < n; v++)
    {
        step.vertexState[v] = AlgoStep::VISITED;
    }
    step.currentEdge = -1;
    int sum = 0;
    for (int v = 0; v < n; v++)
    {
        sum += degreeCount[v];
    }
    step.counterText = "Sum of degrees = " + to_string(sum) + " = 2 x " + to_string(m) + " streets";
    record(steps, step, "COMPLETE", "All three maps are ready. List: O(V+E) memory, matrix: O(V^2), edge list: O(E).");
    result.totalValue = sum;
    result.success = true;
}

void TraversalAlgorithms::bfs(const Graph& graph, int source, bool decisions, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    if (!graph.validVertex(source))
    {
        result.error = "BFS: source vertex does not exist";
        return;
    }
    bool visited[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        visited[v] = false;
    }
    IntQueue queue(n + 1);
    AlgoStep step;
    step.reset(n, graph.getEdgeCount());
    step.setColumns(2, "level", "parent", "");
    step.columnIsVertex[1] = true;
    step.outputName = "Visit order";

    visited[source] = true;
    result.dist[source] = 0;
    queue.enqueue(source);
    step.vertexState[source] = AlgoStep::FRONTIER;
    step.column[0][source] = 0;
    loadQueue(step, queue, "Queue (front -> rear)");
    record(steps, step, "START", "Mark " + graph.getVertex(source).label + " as discovered and put it in the queue.");

    while (!queue.isEmpty())
    {
        if (decisions && queue.size() >= 2)
        {
            int front = queue.peek();
            step.decision = "PICK_VERTEX";
            step.prompt = "Which district does BFS explore next? Click it.";
            step.hint = "BFS uses a FIFO queue: the district that was discovered first is explored first.";
            step.acceptVertex[front] = true;
            step.expected = front;
            step.explanation = graph.getVertex(front).label + " is at the FRONT of the queue.";
            record(steps, step, "DECIDE", "Your move: choose the next district to explore.");
        }
        int u = queue.dequeue();
        result.order[result.orderCount] = u;
        result.orderCount++;
        step.addOutput(u);
        step.currentVertex = u;
        step.currentEdge = -1;
        step.vertexState[u] = AlgoStep::CURRENT;
        loadQueue(step, queue, "Queue (front -> rear)");
        record(steps, step, "DEQUEUE", "Dequeue " + graph.getVertex(u).label + " (level " +
               to_string(result.dist[u]) + ") and scan its streets in alphabetical id order.");

        AdjNode* walker = graph.getAdjacency(u);
        while (walker != NULL)
        {
            int v = walker->neighbor;
            if (!visited[v])
            {
                visited[v] = true;
                result.dist[v] = result.dist[u] + 1;
                result.parent[v] = u;
                result.parentEdge[v] = walker->edgeId;
                queue.enqueue(v);
                step.currentEdge = walker->edgeId;
                step.edgeState[walker->edgeId] = AlgoStep::VISITED;
                step.vertexState[v] = AlgoStep::FRONTIER;
                step.column[0][v] = result.dist[v];
                step.column[1][v] = u;
                loadQueue(step, queue, "Queue (front -> rear)");
                record(steps, step, "DISCOVER", "Discover " + graph.getVertex(v).label + " from " +
                       graph.getVertex(u).label + ": level " + to_string(result.dist[v]) + ", enqueue at the rear.");
            }
            walker = walker->next;
        }
        step.vertexState[u] = AlgoStep::VISITED;
    }
    for (int v = 0; v < n; v++)
    {
        if (result.parentEdge[v] != -1)
        {
            step.edgeState[result.parentEdge[v]] = AlgoStep::ACCEPTED;
        }
    }
    step.currentVertex = -1;
    step.currentEdge = -1;
    step.counterText = "Reached " + to_string(result.orderCount) + " of " + to_string(n) + " districts";
    loadQueue(step, queue, "Queue (front -> rear)");
    record(steps, step, "COMPLETE", "Queue empty: BFS finished. Green streets form the BFS tree (fewest-street routes).");
    result.success = true;
}

void TraversalAlgorithms::dfs(const Graph& graph, int source, bool decisions, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    if (!graph.validVertex(source))
    {
        result.error = "DFS: source vertex does not exist";
        return;
    }
    bool visited[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        visited[v] = false;
    }
    IntStack stack(2 * graph.getEdgeCount() + n + 1);
    AlgoStep step;
    step.reset(n, graph.getEdgeCount());
    step.setColumns(2, "order", "parent", "");
    step.columnIsVertex[1] = true;
    step.outputName = "Visit order";

    stack.push(source);
    step.vertexState[source] = AlgoStep::FRONTIER;
    loadStack(step, stack);
    record(steps, step, "START", "Push " + graph.getVertex(source).label + " on the stack.");

    while (!stack.isEmpty())
    {
        while (!stack.isEmpty() && visited[stack.peek()])
        {
            int old = stack.pop();
            loadStack(step, stack);
            record(steps, step, "SKIP", "Pop " + graph.getVertex(old).label + ": it was already visited, so ignore it.");
        }
        if (stack.isEmpty())
        {
            break;
        }
        if (decisions && distinctUnvisitedInStack(stack, visited, n) >= 2)
        {
            int top = stack.peek();
            step.decision = "PICK_VERTEX";
            step.prompt = "Which district does DFS visit next? Click it.";
            step.hint = "DFS uses a LIFO stack: the district pushed most recently (the TOP) is visited first.";
            step.acceptVertex[top] = true;
            step.expected = top;
            step.explanation = graph.getVertex(top).label + " is on TOP of the stack.";
            record(steps, step, "DECIDE", "Your move: choose the next district to visit.");
        }
        int u = stack.pop();
        visited[u] = true;
        result.order[result.orderCount] = u;
        result.orderCount++;
        step.addOutput(u);
        step.currentVertex = u;
        step.currentEdge = result.parentEdge[u];
        step.vertexState[u] = AlgoStep::CURRENT;
        step.column[0][u] = result.orderCount;
        if (result.parentEdge[u] != -1)
        {
            step.edgeState[result.parentEdge[u]] = AlgoStep::VISITED;
            step.column[1][u] = result.parent[u];
        }
        loadStack(step, stack);
        record(steps, step, "VISIT", "Pop and visit " + graph.getVertex(u).label + " (visit #" +
               to_string(result.orderCount) + ").");

        int neighbors[Graph::MAX_V];
        int neighborEdges[Graph::MAX_V];
        int count = 0;
        AdjNode* walker = graph.getAdjacency(u);
        while (walker != NULL && count < Graph::MAX_V)
        {
            neighbors[count] = walker->neighbor;
            neighborEdges[count] = walker->edgeId;
            count++;
            walker = walker->next;
        }
        string pushed = "";
        for (int i = count - 1; i >= 0; i--)
        {
            int v = neighbors[i];
            if (!visited[v])
            {
                stack.push(v);
                result.parent[v] = u;
                result.parentEdge[v] = neighborEdges[i];
                step.vertexState[v] = AlgoStep::FRONTIER;
                if (pushed != "")
                {
                    pushed += ", ";
                }
                pushed += graph.getVertex(v).label;
            }
        }
        if (pushed != "")
        {
            loadStack(step, stack);
            record(steps, step, "PUSH", "Push unvisited neighbours of " + graph.getVertex(u).label +
                   " in reverse order (" + pushed + ") so the smallest id ends on top.");
        }
        step.vertexState[u] = AlgoStep::VISITED;
    }
    for (int i = 1; i < result.orderCount; i++)
    {
        int v = result.order[i];
        if (result.parentEdge[v] != -1)
        {
            step.edgeState[result.parentEdge[v]] = AlgoStep::ACCEPTED;
        }
    }
    step.currentVertex = -1;
    step.currentEdge = -1;
    step.counterText = "Reached " + to_string(result.orderCount) + " of " + to_string(n) + " districts";
    loadStack(step, stack);
    record(steps, step, "COMPLETE", "Stack empty: DFS finished. Green streets form the DFS tree.");
    result.success = true;
}

void TraversalAlgorithms::connectedComponents(const Graph& graph, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    IntQueue queue(n + 1);
    AlgoStep step;
    step.reset(n, graph.getEdgeCount());
    step.setColumns(1, "component", "", "");
    step.outputName = "One district per component";
    record(steps, step, "START", "Scan districts in id order. Every unlabelled district starts a new component.");

    for (int start = 0; start < n; start++)
    {
        if (result.component[start] != -1)
        {
            continue;
        }
        int id = result.componentCount;
        result.componentCount++;
        for (int v = 0; v < n; v++)
        {
            if (step.vertexState[v] == AlgoStep::ACCEPTED || step.vertexState[v] == AlgoStep::CURRENT)
            {
                step.vertexState[v] = AlgoStep::VISITED;
            }
        }
        result.component[start] = id;
        step.column[0][start] = id + 1;
        step.vertexState[start] = AlgoStep::CURRENT;
        step.currentVertex = start;
        step.addOutput(start);
        queue.enqueue(start);
        loadQueue(step, queue, "Flood-fill queue");
        record(steps, step, "NEW_COMPONENT", graph.getVertex(start).label + " has no label yet: start component #" +
               to_string(id + 1) + ".");
        while (!queue.isEmpty())
        {
            int u = queue.dequeue();
            step.vertexState[u] = AlgoStep::ACCEPTED;
            AdjNode* walker = graph.getAdjacency(u);
            while (walker != NULL)
            {
                int v = walker->neighbor;
                if (result.component[v] == -1)
                {
                    result.component[v] = id;
                    step.column[0][v] = id + 1;
                    step.vertexState[v] = AlgoStep::FRONTIER;
                    step.edgeState[walker->edgeId] = AlgoStep::VISITED;
                    queue.enqueue(v);
                }
                walker = walker->next;
            }
            step.currentVertex = u;
            loadQueue(step, queue, "Flood-fill queue");
            record(steps, step, "LABEL", graph.getVertex(u).label + " belongs to component #" + to_string(id + 1) +
                   "; its unlabelled neighbours join the same component.");
        }
    }
    for (int v = 0; v < n; v++)
    {
        step.vertexState[v] = AlgoStep::ACCEPTED;
    }
    step.currentVertex = -1;
    step.counterText = "Components = " + to_string(result.componentCount);
    record(steps, step, "COMPLETE", "Every district is labelled. The city splits into " +
           to_string(result.componentCount) + " connected component(s).");
    result.success = true;
}

bool TraversalAlgorithms::cycleSearch(const Graph& graph, int u, int parentEdge, bool* visited, AlgoResult& result,
                                      AlgoStep& step, StepList* steps, IntList& path)
{
    visited[u] = true;
    path.add(u);
    step.vertexState[u] = AlgoStep::CURRENT;
    step.currentVertex = u;
    step.clearItems("DFS path (recursion)", false, false);
    for (int i = 0; i < path.size(); i++)
    {
        step.addItem(path.get(i), 0);
    }
    record(steps, step, "VISIT", "Visit " + graph.getVertex(u).label + ". Its parent street is ignored when we look for loops.");

    AdjNode* walker = graph.getAdjacency(u);
    while (walker != NULL)
    {
        int v = walker->neighbor;
        int e = walker->edgeId;
        if (e != parentEdge)
        {
            if (!visited[v])
            {
                result.parent[v] = u;
                result.parentEdge[v] = e;
                step.edgeState[e] = AlgoStep::VISITED;
                step.currentEdge = e;
                if (cycleSearch(graph, v, e, visited, result, step, steps, path))
                {
                    return true;
                }
                step.currentVertex = u;
                step.vertexState[u] = AlgoStep::CURRENT;
            }
            else
            {
                result.flag = true;
                result.witnessEdge = e;
                int walkerVertex = u;
                result.cycleCount = 0;
                while (walkerVertex != -1 && walkerVertex != v && result.cycleCount < Graph::MAX_V)
                {
                    result.cycle[result.cycleCount] = walkerVertex;
                    result.cycleCount++;
                    walkerVertex = result.parent[walkerVertex];
                }
                result.cycle[result.cycleCount] = v;
                result.cycleCount++;
                for (int i = 0; i < result.cycleCount; i++)
                {
                    step.vertexState[result.cycle[i]] = AlgoStep::REJECTED;
                }
                for (int i = 0; i + 1 < result.cycleCount; i++)
                {
                    step.edgeState[result.parentEdge[result.cycle[i]]] = AlgoStep::REJECTED;
                    result.edgeChosen[result.parentEdge[result.cycle[i]]] = true;
                }
                step.edgeState[e] = AlgoStep::REJECTED;
                result.edgeChosen[e] = true;
                step.currentEdge = e;
                step.counterText = "Cycle length = " + to_string(result.cycleCount);
                record(steps, step, "BACK_EDGE", "Street " + graph.edgeName(e) + " reaches " + graph.getVertex(v).label +
                       ", which is already on the DFS path and is not the parent. That closes a cycle!");
                return true;
            }
        }
        walker = walker->next;
    }
    step.vertexState[u] = AlgoStep::VISITED;
    path.removeLast();
    return false;
}

void TraversalAlgorithms::detectCycle(const Graph& graph, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    bool visited[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        visited[v] = false;
    }
    AlgoStep step;
    step.reset(n, graph.getEdgeCount());
    record(steps, step, "START", "Run DFS. A street to an already-visited district (other than the parent) proves a cycle.");
    IntList path;
    for (int start = 0; start < n && !result.flag; start++)
    {
        if (!visited[start])
        {
            path.clear();
            cycleSearch(graph, start, -1, visited, result, step, steps, path);
        }
    }
    if (!result.flag)
    {
        step.currentVertex = -1;
        step.currentEdge = -1;
        record(steps, step, "COMPLETE", "DFS found no back edge: the graph is a forest (no cycle).");
    }
    result.success = true;
}
