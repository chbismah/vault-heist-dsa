#include "OrderAlgorithms.h"

void OrderAlgorithms::record(StepList* steps, AlgoStep& step, const string& action, const string& message)
{
    step.action = action;
    step.message = message;
    if (steps != NULL)
    {
        steps->add(step);
    }
    step.clearDecision();
}

void OrderAlgorithms::loadQueue(AlgoStep& step, const IntQueue& queue, const string& name)
{
    step.clearItems(name, false, false);
    for (int i = 0; i < queue.size(); i++)
    {
        step.addItem(queue.itemAt(i), 0);
    }
}

void OrderAlgorithms::findRemainingCycle(const Graph& graph, const bool* removed, AlgoResult& result)
{
    int n = graph.getVertexCount();
    int start = -1;
    for (int v = 0; v < n; v++)
    {
        if (!removed[v])
        {
            start = v;
            break;
        }
    }
    result.cycleCount = 0;
    if (start == -1)
    {
        return;
    }
    int position[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        position[v] = -1;
    }
    int walk[Graph::MAX_V + 1];
    int length = 0;
    int current = start;
    while (current != -1 && position[current] == -1 && length < Graph::MAX_V)
    {
        position[current] = length;
        walk[length] = current;
        length++;
        int next = -1;
        AdjNode* walker = graph.getIncoming(current);
        while (walker != NULL)
        {
            if (!removed[walker->neighbor])
            {
                next = walker->neighbor;
                break;
            }
            walker = walker->next;
        }
        current = next;
    }
    if (current == -1 || position[current] == -1)
    {
        return;
    }
    for (int i = length - 1; i >= position[current]; i--)
    {
        result.cycle[result.cycleCount] = walk[i];
        result.cycleCount++;
    }
}

void OrderAlgorithms::kahn(const Graph& graph, const IntList* preferred, bool decisions, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    int m = graph.getEdgeCount();
    AlgoStep step;
    step.reset(n, m);
    step.setColumns(1, "in-degree", "", "");
    step.outputName = "Heist schedule";
    if (!graph.isDirected())
    {
        result.error = "Topological sort needs a directed graph.";
        record(steps, step, "REJECT", result.error);
        return;
    }
    int indegree[Graph::MAX_V];
    bool removed[Graph::MAX_V];
    IntQueue queue(n + 1);
    for (int v = 0; v < n; v++)
    {
        indegree[v] = graph.inDegree(v);
        removed[v] = false;
        step.column[0][v] = indegree[v];
    }
    for (int v = 0; v < n; v++)
    {
        if (indegree[v] == 0)
        {
            queue.enqueue(v);
            step.vertexState[v] = AlgoStep::FRONTIER;
        }
    }
    loadQueue(step, queue, "Ready queue (in-degree 0)");
    record(steps, step, "START", "Count incoming arrows for every task. Tasks with in-degree 0 have no prerequisite: they are ready.");

    int outIndex = 0;
    while (!queue.isEmpty())
    {
        int front = queue.peek();
        int chosen = front;
        if (preferred != NULL && outIndex < preferred->size())
        {
            int wanted = preferred->get(outIndex);
            if (queue.contains(wanted))
            {
                chosen = wanted;
            }
        }
        if (decisions && queue.size() >= 2)
        {
            step.decision = "PICK_VERTEX";
            step.prompt = "Schedule the next task: click ANY task whose in-degree is 0 (any blue task).";
            step.hint = "A task is ready when all of its prerequisite arrows have been removed (in-degree 0).";
            for (int i = 0; i < queue.size(); i++)
            {
                step.acceptVertex[queue.itemAt(i)] = true;
            }
            step.expected = front;
            step.explanation = "Every task in the ready queue is a valid choice - topological orders are not unique.";
            step.currentVertex = -1;
            step.currentEdge = -1;
            record(steps, step, "DECIDE", "Your move: several tasks are ready.");
        }
        queue.removeValue(chosen);
        removed[chosen] = true;
        result.order[result.orderCount] = chosen;
        result.orderCount++;
        outIndex++;
        step.addOutput(chosen);
        step.currentVertex = chosen;
        step.currentEdge = -1;
        step.vertexState[chosen] = AlgoStep::ACCEPTED;
        loadQueue(step, queue, "Ready queue (in-degree 0)");
        record(steps, step, "OUTPUT", "Schedule " + graph.getVertex(chosen).label + " as task #" +
               to_string(result.orderCount) + ". Remove its outgoing arrows.");

        AdjNode* walker = graph.getAdjacency(chosen);
        while (walker != NULL)
        {
            int v = walker->neighbor;
            indegree[v]--;
            step.column[0][v] = indegree[v];
            step.edgeState[walker->edgeId] = AlgoStep::VISITED;
            step.currentEdge = walker->edgeId;
            string text = "Arrow " + graph.edgeName(walker->edgeId) + " removed: in-degree of " +
                          graph.getVertex(v).label + " becomes " + to_string(indegree[v]) + ".";
            if (indegree[v] == 0)
            {
                queue.enqueue(v);
                step.vertexState[v] = AlgoStep::FRONTIER;
                text += " It is now ready - enqueue it.";
            }
            loadQueue(step, queue, "Ready queue (in-degree 0)");
            record(steps, step, "DECREMENT", text);
            walker = walker->next;
        }
    }
    step.currentVertex = -1;
    step.currentEdge = -1;
    if (result.orderCount == n)
    {
        result.success = true;
        step.counterText = "Scheduled " + to_string(n) + " / " + to_string(n);
        record(steps, step, "COMPLETE", "All tasks scheduled. Every arrow points forward in this order: a valid topological order.");
        return;
    }
    result.success = false;
    result.flag = true;
    findRemainingCycle(graph, removed, result);
    int remaining = n - result.orderCount;
    for (int v = 0; v < n; v++)
    {
        if (!removed[v])
        {
            result.vertexMarked[v] = true;
        }
    }
    step.counterText = "Scheduled " + to_string(result.orderCount) + " / " + to_string(n);
    if (decisions)
    {
        step.decision = "CHOICE";
        step.prompt = "The ready queue is EMPTY but " + to_string(remaining) + " task(s) are still unscheduled. What does this prove?";
        step.hint = "Every remaining task still waits for another remaining task...";
        step.options[0] = "A directed cycle exists - no valid order";
        step.options[1] = "Schedule the task with the smallest in-degree";
        step.options[2] = "Restart Kahn from another task";
        step.optionCount = 3;
        step.correctOption = 0;
        step.explanation = "Kahn outputs fewer than V tasks exactly when the graph contains a directed cycle.";
        record(steps, step, "DECIDE", "Your move: Kahn's algorithm is stuck.");
    }
    for (int v = 0; v < n; v++)
    {
        if (!removed[v])
        {
            step.vertexState[v] = AlgoStep::REJECTED;
        }
    }
    string names = "";
    for (int i = 0; i < result.cycleCount; i++)
    {
        int from = result.cycle[i];
        int to = result.cycle[(i + 1) % result.cycleCount];
        int e = graph.findEdge(from, to);
        if (e != -1)
        {
            step.edgeState[e] = AlgoStep::REJECTED;
            result.edgeChosen[e] = true;
        }
        names += graph.getVertex(from).label + " -> ";
    }
    if (result.cycleCount > 0)
    {
        names += graph.getVertex(result.cycle[0]).label;
    }
    record(steps, step, "CYCLE", "Impossible schedule! Only " + to_string(result.orderCount) + " of " + to_string(n) +
           " tasks could be ordered. Directed cycle: " + names + ".");
}

void OrderAlgorithms::buildOddCycle(const Graph& graph, int u, int v, const int* parent, const int* depth, AlgoResult& result)
{
    int pathU[Graph::MAX_V];
    int pathV[Graph::MAX_V];
    int countU = 0;
    int countV = 0;
    int a = u;
    int b = v;
    while (depth[a] > depth[b] && countU < Graph::MAX_V)
    {
        pathU[countU] = a;
        countU++;
        a = parent[a];
    }
    while (depth[b] > depth[a] && countV < Graph::MAX_V)
    {
        pathV[countV] = b;
        countV++;
        b = parent[b];
    }
    while (a != b && a != -1 && b != -1 && countU < Graph::MAX_V && countV < Graph::MAX_V)
    {
        pathU[countU] = a;
        countU++;
        a = parent[a];
        pathV[countV] = b;
        countV++;
        b = parent[b];
    }
    result.cycleCount = 0;
    for (int i = 0; i < countU; i++)
    {
        result.cycle[result.cycleCount] = pathU[i];
        result.cycleCount++;
    }
    if (a != -1)
    {
        result.cycle[result.cycleCount] = a;
        result.cycleCount++;
    }
    for (int i = countV - 1; i >= 0; i--)
    {
        result.cycle[result.cycleCount] = pathV[i];
        result.cycleCount++;
    }
}

void OrderAlgorithms::bipartite(const Graph& graph, bool colorDecisions, bool conflictDecision, AlgoResult& result, StepList* steps)
{
    result.reset();
    int n = graph.getVertexCount();
    int m = graph.getEdgeCount();
    AlgoStep step;
    step.reset(n, m);
    step.setColumns(2, "team", "depth", "");
    step.outputName = "Colouring order";
    int depth[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        depth[v] = 0;
    }
    IntQueue queue(n + 1);
    record(steps, step, "START", "Two-colour the crew with BFS: every conflict street must join a Crimson and an Azure member.");

    for (int start = 0; start < n; start++)
    {
        if (result.color[start] != -1)
        {
            continue;
        }
        result.color[start] = 0;
        depth[start] = 0;
        step.vertexState[start] = AlgoStep::GROUP_A;
        step.column[0][start] = 0;
        step.column[1][start] = 0;
        step.currentVertex = start;
        step.addOutput(start);
        queue.enqueue(start);
        loadQueue(step, queue, "BFS queue");
        record(steps, step, "START_COMPONENT", graph.getVertex(start).label + " is uncoloured: put them on the Crimson team (A).");

        while (!queue.isEmpty())
        {
            int u = queue.dequeue();
            step.currentVertex = u;
            step.currentEdge = -1;
            loadQueue(step, queue, "BFS queue");
            record(steps, step, "DEQUEUE", "Dequeue " + graph.getVertex(u).label + " and check every conflict street.");
            AdjNode* walker = graph.getAdjacency(u);
            while (walker != NULL)
            {
                int v = walker->neighbor;
                int e = walker->edgeId;
                step.currentEdge = e;
                if (result.color[v] == -1)
                {
                    int needed = 1 - result.color[u];
                    if (colorDecisions)
                    {
                        step.decision = "CHOICE";
                        step.prompt = graph.getVertex(v).label + " clashes with " + graph.getVertex(u).label + " (" +
                                      (result.color[u] == 0 ? string("Crimson") : string("Azure")) +
                                      "). Which team must " + graph.getVertex(v).label + " join?";
                        step.hint = "Two members joined by a conflict street must be on opposite teams.";
                        step.options[0] = "Crimson team (A)";
                        step.options[1] = "Azure team (B)";
                        step.optionCount = 2;
                        step.correctOption = needed;
                        step.expected = needed;
                        step.explanation = "Opposite of " + graph.getVertex(u).label + "'s team.";
                        record(steps, step, "DECIDE", "Your move: assign a team.");
                    }
                    result.color[v] = needed;
                    result.parent[v] = u;
                    result.parentEdge[v] = e;
                    depth[v] = depth[u] + 1;
                    step.vertexState[v] = needed == 0 ? AlgoStep::GROUP_A : AlgoStep::GROUP_B;
                    step.column[0][v] = needed;
                    step.column[1][v] = depth[v];
                    step.edgeState[e] = AlgoStep::VISITED;
                    step.addOutput(v);
                    queue.enqueue(v);
                    loadQueue(step, queue, "BFS queue");
                    record(steps, step, "COLOR", graph.getVertex(v).label + " joins the " +
                           (needed == 0 ? string("Crimson") : string("Azure")) + " team.");
                }
                else if (result.color[v] == result.color[u])
                {
                    if (conflictDecision)
                    {
                        step.decision = "PICK_EDGE";
                        step.prompt = "Conflict! Click a street whose two crew members are on the SAME team.";
                        step.hint = "Look for a street with the same colour at both ends.";
                        for (int x = 0; x < m; x++)
                        {
                            const Edge& edge = graph.getEdge(x);
                            if (result.color[edge.from] != -1 && result.color[edge.from] == result.color[edge.to])
                            {
                                step.acceptEdge[x] = true;
                            }
                        }
                        step.expected = e;
                        step.explanation = graph.edgeName(e) + " joins two members of the same team.";
                        step.currentEdge = -1;
                        record(steps, step, "DECIDE", "Your move: find the broken street.");
                        step.currentEdge = e;
                    }
                    result.success = false;
                    result.flag = true;
                    result.witnessEdge = e;
                    buildOddCycle(graph, u, v, result.parent, depth, result);
                    step.edgeState[e] = AlgoStep::REJECTED;
                    for (int i = 0; i < result.cycleCount; i++)
                    {
                        int from = result.cycle[i];
                        int to = result.cycle[(i + 1) % result.cycleCount];
                        int edgeId = graph.findEdge(from, to);
                        if (edgeId != -1)
                        {
                            step.edgeState[edgeId] = AlgoStep::REJECTED;
                            result.edgeChosen[edgeId] = true;
                        }
                    }
                    step.counterText = "Odd cycle length = " + to_string(result.cycleCount);
                    record(steps, step, "CONFLICT", graph.edgeName(e) + " joins two members of the same team. "
                           "It closes an ODD cycle of length " + to_string(result.cycleCount) + ": the crew is NOT bipartite.");
                    return;
                }
                walker = walker->next;
            }
        }
    }
    for (int e = 0; e < m; e++)
    {
        step.edgeState[e] = AlgoStep::ACCEPTED;
    }
    step.currentVertex = -1;
    step.currentEdge = -1;
    step.counterText = "Bipartite: yes";
    record(steps, step, "COMPLETE", "Every conflict street joins Crimson to Azure. The crew splits into two teams: bipartite!");
    result.success = true;
}
