#include "CutAlgorithms.h"

CutAlgorithms::CutAlgorithms()
{
    timer = 1;
    revealVerdicts = true;
    askDecisions = false;
}

void CutAlgorithms::record(StepList* steps, AlgoStep& step, const string& action, const string& message)
{
    step.action = action;
    step.message = message;
    if (steps != NULL)
    {
        steps->add(step);
    }
    step.clearDecision();
}

void CutAlgorithms::loadPath(AlgoStep& step, const IntList& path)
{
    step.clearItems("DFS call stack (root -> current)", false, false);
    for (int i = 0; i < path.size(); i++)
    {
        step.addItem(path.get(i), 0);
    }
}

void CutAlgorithms::search(const Graph& graph, int u, int parentEdge, AlgoResult& result, AlgoStep& step,
                           StepList* steps, IntList& path)
{
    result.disc[u] = timer;
    result.low[u] = timer;
    timer++;
    path.add(u);
    step.vertexState[u] = AlgoStep::CURRENT;
    step.currentVertex = u;
    step.column[0][u] = result.disc[u];
    step.column[1][u] = result.low[u];
    loadPath(step, path);
    record(steps, step, "DISCOVER", "Discover " + graph.getVertex(u).label + ": disc = low = " + to_string(result.disc[u]) + ".");

    int children = 0;
    AdjNode* walker = graph.getAdjacency(u);
    while (walker != NULL)
    {
        int v = walker->neighbor;
        int e = walker->edgeId;
        if (e == parentEdge)
        {
            walker = walker->next;
            continue;
        }
        if (result.disc[v] == 0)
        {
            children++;
            result.parent[v] = u;
            result.parentEdge[v] = e;
            step.edgeState[e] = AlgoStep::VISITED;
            step.currentEdge = e;
            step.column[2][v] = u;
            search(graph, v, e, result, step, steps, path);
            step.currentVertex = u;
            step.currentEdge = e;
            step.vertexState[u] = AlgoStep::CURRENT;
            int before = result.low[u];
            if (result.low[v] < result.low[u])
            {
                result.low[u] = result.low[v];
            }
            step.column[1][u] = result.low[u];
            loadPath(step, path);
            record(steps, step, "RETURN", "Back at " + graph.getVertex(u).label + ": low = min(" + to_string(before) +
                   ", low[" + graph.getVertex(v).label + "] = " + to_string(result.low[v]) + ") = " + to_string(result.low[u]) + ".");
            if (result.low[v] > result.disc[u])
            {
                result.edgeChosen[e] = true;
                if (revealVerdicts)
                {
                    step.edgeState[e] = AlgoStep::REJECTED;
                    record(steps, step, "BRIDGE", "low[" + graph.getVertex(v).label + "] = " + to_string(result.low[v]) +
                           " > disc[" + graph.getVertex(u).label + "] = " + to_string(result.disc[u]) + ": " +
                           graph.edgeName(e) + " is a BRIDGE.");
                }
            }
            if (result.parent[u] != -1 && result.low[v] >= result.disc[u] && !result.vertexMarked[u])
            {
                result.vertexMarked[u] = true;
                if (revealVerdicts)
                {
                    record(steps, step, "CUT_VERTEX", "low[" + graph.getVertex(v).label + "] >= disc[" +
                           graph.getVertex(u).label + "]: " + graph.getVertex(u).label + " is an ARTICULATION POINT.");
                }
            }
        }
        else if (result.disc[v] < result.disc[u])
        {
            int before = result.low[u];
            if (askDecisions)
            {
                step.edgeState[e] = AlgoStep::FRONTIER;
                step.currentEdge = e;
                step.decision = "CHOICE";
                step.prompt = "Back street " + graph.edgeName(e) + " reaches an ancestor with disc " + to_string(result.disc[v]) +
                              ". low[" + graph.getVertex(u).label + "] is " + to_string(before) + ". What is the new low?";
                step.hint = "low[u] = min(low[u], disc[v]) for a back street u - v.";
                step.options[0] = "low stays " + to_string(before);
                step.options[1] = "low becomes " + to_string(result.disc[v]);
                step.optionCount = 2;
                step.correctOption = result.disc[v] < before ? 1 : 0;
                step.expected = step.correctOption;
                step.explanation = "min(" + to_string(before) + ", " + to_string(result.disc[v]) + ") = " +
                                   to_string(result.disc[v] < before ? result.disc[v] : before) + ".";
                record(steps, step, "DECIDE", "Your move: update the low-link value.");
            }
            if (result.disc[v] < result.low[u])
            {
                result.low[u] = result.disc[v];
            }
            step.edgeState[e] = AlgoStep::FRONTIER;
            step.currentEdge = e;
            step.column[1][u] = result.low[u];
            record(steps, step, "BACK_EDGE", "Back edge " + graph.edgeName(e) + " to an ancestor: low[" +
                   graph.getVertex(u).label + "] = min(" + to_string(before) + ", disc[" + graph.getVertex(v).label +
                   "] = " + to_string(result.disc[v]) + ") = " + to_string(result.low[u]) + ".");
        }
        walker = walker->next;
    }
    if (result.parent[u] == -1 && children >= 2)
    {
        result.vertexMarked[u] = true;
        if (revealVerdicts)
        {
            record(steps, step, "CUT_VERTEX", graph.getVertex(u).label + " is the DFS root with " + to_string(children) +
                   " children: it is an ARTICULATION POINT.");
        }
    }
    step.vertexState[u] = AlgoStep::VISITED;
    path.removeLast();
}

void CutAlgorithms::findBridgesAndCutVertices(const Graph& graph, bool reveal, bool decisions, AlgoResult& result, StepList* steps)
{
    result.reset();
    revealVerdicts = reveal;
    askDecisions = decisions;
    timer = 1;
    int n = graph.getVertexCount();
    AlgoStep step;
    step.reset(n, graph.getEdgeCount());
    step.setColumns(3, "disc", "low", "parent");
    step.columnIsVertex[2] = true;
    if (graph.isDirected())
    {
        result.error = "Bridges and articulation points are defined here for undirected graphs.";
        record(steps, step, "REJECT", result.error);
        return;
    }
    record(steps, step, "START", "DFS stamps each district with disc (discovery time) and low (smallest disc reachable "
           "using tree streets down and ONE back street up).");
    IntList path;
    for (int v = 0; v < n; v++)
    {
        if (result.disc[v] == 0)
        {
            path.clear();
            search(graph, v, -1, result, step, steps, path);
        }
    }
    int cutCount = 0;
    int bridgeCount = 0;
    for (int v = 0; v < n; v++)
    {
        if (result.vertexMarked[v])
        {
            cutCount++;
            if (reveal)
            {
                step.vertexState[v] = AlgoStep::REJECTED;
            }
        }
    }
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        if (result.edgeChosen[e])
        {
            bridgeCount++;
        }
        if (step.edgeState[e] == AlgoStep::VISITED)
        {
            step.edgeState[e] = reveal && result.edgeChosen[e] ? AlgoStep::REJECTED : AlgoStep::VISITED;
        }
    }
    result.totalValue = cutCount;
    result.componentCount = bridgeCount;
    step.currentVertex = -1;
    step.currentEdge = -1;
    loadPath(step, path);
    if (reveal)
    {
        step.counterText = to_string(cutCount) + " articulation point(s), " + to_string(bridgeCount) + " bridge(s)";
        record(steps, step, "COMPLETE", "DFS finished. Red districts and streets are the weak points of the network.");
    }
    else
    {
        step.counterText = "Use the disc / low table";
        record(steps, step, "COMPLETE", "DFS finished. Use the disc / low table to find the weak points.");
    }
    result.success = true;
}
