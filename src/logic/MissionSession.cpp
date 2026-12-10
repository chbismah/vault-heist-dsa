#include "MissionSession.h"

MissionSession::MissionSession()
{
    level = NULL;
    phaseCount = 0;
    phaseIndex = 0;
    stepIndex = 0;
    answeredStep = -1;
    routeLength = 0;
    playerVertex = -1;
    optimalLength = 0;
    eventCount = 0;
    started = false;
    finished = false;
    failed = false;
    stars = 0;
    decisionsTotal = 0;
    decisionsCorrect = 0;
    clearSelection();
}

void MissionSession::pushEvent(const string& name)
{
    if (eventCount < MAX_EVENTS)
    {
        events[eventCount] = name;
        eventCount++;
    }
}

string MissionSession::popEvent()
{
    if (eventCount == 0)
    {
        return "";
    }
    string first = events[0];
    for (int i = 0; i < eventCount - 1; i++)
    {
        events[i] = events[i + 1];
    }
    eventCount--;
    return first;
}

MissionPhase& MissionSession::addPhase(const string& title, const string& intro, const string& kind, int graphIndex)
{
    MissionPhase& phase = phases[phaseCount];
    phase.reset();
    phase.title = title;
    phase.intro = intro;
    phase.kind = kind;
    phase.graphIndex = graphIndex;
    if (phaseCount < MAX_PHASES - 1)
    {
        phaseCount++;
    }
    return phase;
}

AlgoStep MissionSession::neutralStep(const Graph& graph)
{
    AlgoStep step;
    step.reset(graph.getVertexCount(), graph.getEdgeCount());
    return step;
}

void MissionSession::addDecisionCopy(MissionPhase& phase, const AlgoStep& base, const string& decision,
                                     const string& prompt, const string& hint, const string& explanation)
{
    AlgoStep step = base;
    step.clearDecision();
    step.action = "DECIDE";
    step.message = "Your move: " + prompt;
    step.decision = decision;
    step.prompt = prompt;
    step.hint = hint;
    step.explanation = explanation;
    phase.steps.add(step);
}

void MissionSession::addInfoCopy(MissionPhase& phase, const AlgoStep& base, const string& action, const string& message)
{
    AlgoStep step = base;
    step.clearDecision();
    step.action = action;
    step.message = message;
    phase.steps.add(step);
}

string MissionSession::vertexList(const Graph& graph, const bool* marks)
{
    string text = "";
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        if (marks[v])
        {
            if (text != "")
            {
                text += ", ";
            }
            text += graph.getVertex(v).label;
        }
    }
    if (text == "")
    {
        return "none";
    }
    return text;
}

string MissionSession::edgeList(const Graph& graph, const bool* marks)
{
    string text = "";
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        if (marks[e])
        {
            if (text != "")
            {
                text += ", ";
            }
            text += graph.edgeName(e);
        }
    }
    if (text == "")
    {
        return "none";
    }
    return text;
}

string MissionSession::orderList(const Graph& graph, const int* order, int count)
{
    string text = "";
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
        {
            text += " > ";
        }
        text += graph.getVertex(order[i]).label;
    }
    return text;
}

bool MissionSession::begin(const LevelData& levelData)
{
    level = &levelData;
    restart();
    return started;
}

void MissionSession::restart()
{
    for (int i = 0; i < MAX_PHASES; i++)
    {
        phases[i].reset();
    }
    phaseCount = 0;
    phaseIndex = 0;
    stepIndex = 0;
    answeredStep = -1;
    eventCount = 0;
    feedback = "";
    feedbackKind = "";
    finished = false;
    failed = false;
    stars = 0;
    report.clear();
    routeLength = 0;
    playerVertex = -1;
    optimalLength = 0;
    decisionsTotal = 0;
    decisionsCorrect = 0;
    referenceAnswer = "";
    clearSelection();
    started = false;
    if (level == NULL || !level->loaded)
    {
        feedback = "This mission could not be loaded.";
        feedbackKind = "BAD";
        return;
    }
    if (level->isRouteLevel())
    {
        score.startRouteLevel(level->expectCost, level->mistakeBudget);
    }
    else
    {
        score.startSelectionLevel(level->mistakeBudget);
    }
    string type = level->type;
    if (type == "MAP_CITY")
    {
        buildMapCity();
    }
    else if (type == "SCOUT")
    {
        buildScout();
    }
    else if (type == "DIJKSTRA")
    {
        buildDijkstra();
    }
    else if (type == "BELLMAN_FORD")
    {
        buildBellmanFord();
    }
    else if (type == "KRUSKAL")
    {
        buildKruskal();
    }
    else if (type == "PRIM")
    {
        buildPrim();
    }
    else if (type == "KAHN")
    {
        buildKahn();
    }
    else if (type == "BIPARTITE")
    {
        buildBipartite();
    }
    else if (type == "CUTS")
    {
        buildCuts();
    }
    else if (type == "FLOW")
    {
        buildFlow();
    }
    else
    {
        feedback = "Unknown mission type: " + type;
        feedbackKind = "BAD";
        return;
    }
    if (phaseCount == 0 || phases[0].steps.size() == 0)
    {
        feedback = "The mission has no steps.";
        feedbackKind = "BAD";
        return;
    }
    started = true;
    countDecisions();
    enterPhase();
    pushEvent("START");
}

void MissionSession::countDecisions()
{
    decisionsTotal = 0;
    for (int p = 0; p < phaseCount; p++)
    {
        for (int i = 0; i < phases[p].steps.size(); i++)
        {
            if (phases[p].steps.get(i)->isDecision())
            {
                decisionsTotal++;
            }
        }
        if (phases[p].kind == "ROUTE")
        {
            decisionsTotal++;
        }
    }
}

void MissionSession::buildMapCity()
{
    const Graph& graph = level->graphA;
    int n = graph.getVertexCount();
    int m = graph.getEdgeCount();
    MissionPhase& build = addPhase("Read the stolen maps",
        "Press Step to copy each street into the adjacency list, the adjacency matrix and the edge list.", "STEPS", 0);
    traversal.buildRepresentations(graph, build.result, &build.steps);

    MissionPhase& quiz = addPhase("Owl intel quiz",
        "Pip has questions. Use the graph and the three maps in the state panel to answer.", "STEPS", 0);
    AlgoStep base = neutralStep(graph);
    base.setColumns(1, "degree", "", "");
    base.outputName = "Edge list (from, to, weight)";
    base.outputIsEdges = true;
    int maxDegree = -1;
    for (int v = 0; v < n; v++)
    {
        base.column[0][v] = graph.degree(v);
        if (graph.degree(v) > maxDegree)
        {
            maxDegree = graph.degree(v);
        }
    }
    for (int e = 0; e < m; e++)
    {
        base.addOutput(e);
    }
    base.counterText = "V = " + to_string(n) + ", E = " + to_string(m);

    bool marks[Graph::MAX_V];
    for (int v = 0; v < n; v++)
    {
        marks[v] = graph.degree(v) == maxDegree;
    }
    addDecisionCopy(quiz, base, "PICK_VERTEX", "Which district has the HIGHEST degree (the most streets)? Click it.",
                    "The degree is the length of a district's adjacency list.",
                    vertexList(graph, marks) + " has degree " + to_string(maxDegree) + ".");
    for (int v = 0; v < n; v++)
    {
        quiz.steps.last()->acceptVertex[v] = marks[v];
    }

    int focus = level->focusVertex;
    if (!graph.validVertex(focus))
    {
        focus = 0;
    }
    for (int v = 0; v < n; v++)
    {
        marks[v] = graph.findEdge(focus, v) != -1;
    }
    AlgoStep focusBase = base;
    focusBase.currentVertex = focus;
    focusBase.vertexState[focus] = AlgoStep::CURRENT;
    addDecisionCopy(quiz, focusBase, "MULTI_VERTEX", "Select EVERY neighbour of " + graph.getVertex(focus).label +
                    " (gold), then press Confirm.", "Read list[" + graph.getVertex(focus).label + "] in the adjacency list.",
                    "list[" + graph.getVertex(focus).label + "] = " + vertexList(graph, marks) + ".");
    for (int v = 0; v < n; v++)
    {
        quiz.steps.last()->acceptVertex[v] = marks[v];
    }

    int a = level->pairA;
    int b = level->pairB;
    if (!graph.validVertex(a) || !graph.validVertex(b))
    {
        a = 0;
        b = 1;
    }
    AlgoStep pairBase = base;
    pairBase.vertexState[a] = AlgoStep::CURRENT;
    pairBase.vertexState[b] = AlgoStep::CURRENT;
    int cell = graph.matrixValue(a, b);
    addDecisionCopy(quiz, pairBase, "CHOICE", "In the adjacency matrix, what is stored in row " + graph.getVertex(a).label +
                    ", column " + graph.getVertex(b).label + "?", "A cell is 1 exactly when a street joins the two districts.",
                    "matrix[" + graph.getVertex(a).label + "][" + graph.getVertex(b).label + "] = " + to_string(cell) + ".");
    quiz.steps.last()->options[0] = "0 - no direct street";
    quiz.steps.last()->options[1] = "1 - a direct street";
    quiz.steps.last()->optionCount = 2;
    quiz.steps.last()->correctOption = cell;

    int minWeight = Graph::INF;
    for (int e = 0; e < m; e++)
    {
        if (graph.getEdge(e).weight < minWeight)
        {
            minWeight = graph.getEdge(e).weight;
        }
    }
    bool edgeMarks[Graph::MAX_E];
    for (int e = 0; e < m; e++)
    {
        edgeMarks[e] = graph.getEdge(e).weight == minWeight;
    }
    addDecisionCopy(quiz, base, "PICK_EDGE", "Scan the edge list: click the CHEAPEST street (smallest weight).",
                    "Every record in the edge list has a weight - find the minimum.",
                    edgeList(graph, edgeMarks) + " has weight " + to_string(minWeight) + ".");
    for (int e = 0; e < m; e++)
    {
        quiz.steps.last()->acceptEdge[e] = edgeMarks[e];
    }

    int degreeSum = 0;
    for (int v = 0; v < n; v++)
    {
        degreeSum += graph.degree(v);
    }
    addDecisionCopy(quiz, base, "CHOICE", "The degrees add up to " + to_string(degreeSum) +
                    ". How many records does the edge list hold?", "Each undirected street is counted twice in the degree sum.",
                    "Sum of degrees = 2E, so E = " + to_string(degreeSum / 2) + ".");
    quiz.steps.last()->options[0] = to_string(degreeSum);
    quiz.steps.last()->options[1] = to_string(m);
    quiz.steps.last()->options[2] = to_string(n);
    quiz.steps.last()->options[3] = to_string(n * n);
    quiz.steps.last()->optionCount = 4;
    quiz.steps.last()->correctOption = 1;

    addDecisionCopy(quiz, base, "CHOICE", "Which map answers 'is there a street between A and B?' in O(1) time?",
                    "One map stores a cell for EVERY pair of districts.", "The adjacency matrix is indexed directly by [A][B].");
    quiz.steps.last()->options[0] = "Adjacency list";
    quiz.steps.last()->options[1] = "Adjacency matrix";
    quiz.steps.last()->options[2] = "Edge list";
    quiz.steps.last()->optionCount = 3;
    quiz.steps.last()->correctOption = 1;

    addDecisionCopy(quiz, base, "CHOICE", "Kruskal must sort every street by weight. Which map is the natural input?",
                    "Sorting needs one record per street.", "The edge list is exactly one (from, to, weight) record per street.");
    quiz.steps.last()->options[0] = "Adjacency list";
    quiz.steps.last()->options[1] = "Adjacency matrix";
    quiz.steps.last()->options[2] = "Edge list";
    quiz.steps.last()->optionCount = 3;
    quiz.steps.last()->correctOption = 2;

    addInfoCopy(quiz, base, "COMPLETE", "Intel verified. Rook can read every map of the castle grounds.");

    for (int v = 0; v < n; v++)
    {
        marks[v] = graph.degree(v) == maxDegree;
    }
    referenceAnswer = "Highest degree: " + vertexList(graph, marks) + " (" + to_string(maxDegree) + "). Sum of degrees " +
                      to_string(degreeSum) + " = 2E, E = " + to_string(m) + ". Matrix size " + to_string(n) + "x" +
                      to_string(n) + ". O(1) lookup: adjacency matrix. Sorting input: edge list.";
}

void MissionSession::buildScout()
{
    const Graph& graph = level->graphA;
    int source = level->source;
    MissionPhase& bfs = addPhase("BFS: ripples from the Vault",
        "BFS explores in layers with a FIFO queue. When districts wait in the queue, click the one BFS explores next.", "STEPS", 0);
    traversal.bfs(graph, source, true, bfs.result, &bfs.steps);

    MissionPhase& dfs = addPhase("DFS: one deep tunnel",
        "DFS dives deep with a LIFO stack. Click the district DFS visits next.", "STEPS", 0);
    traversal.dfs(graph, source, true, dfs.result, &dfs.steps);

    MissionPhase& comps = addPhase("Count the components",
        "Some towers cannot be reached from the Vault. How many separate pieces is the city in?", "STEPS", 0);
    StepList temp;
    traversal.connectedComponents(graph, comps.result, &temp);
    addDecisionCopy(comps, neutralStep(graph), "CHOICE", "How many connected components does this part of the castle have?",
                    "A component is a group of districts that can all reach each other.",
                    "Flood-filling from every unlabelled district finds " + to_string(comps.result.componentCount) + " components.");
    for (int i = 0; i < 4; i++)
    {
        comps.steps.last()->options[i] = to_string(i + 1);
    }
    comps.steps.last()->optionCount = 4;
    comps.steps.last()->correctOption = comps.result.componentCount - 1;
    for (int i = 0; i < temp.size(); i++)
    {
        comps.steps.add(*temp.get(i));
    }

    MissionPhase& cycle = addPhase("Find the guards' loop",
        "DFS treats a street back to an already-visited district (not the parent) as proof of a cycle.", "STEPS", 0);
    StepList cycleSteps;
    traversal.detectCycle(graph, cycle.result, &cycleSteps);
    if (cycle.result.flag)
    {
        addDecisionCopy(cycle, neutralStep(graph), "PICK_EDGE", "The guards patrol a loop. Click any street that lies on a CYCLE.",
                        "A street is on a cycle if you could still walk between its two ends after removing it.",
                        "The loop is " + edgeList(graph, cycle.result.edgeChosen) + ".");
        for (int e = 0; e < graph.getEdgeCount(); e++)
        {
            cycle.steps.last()->acceptEdge[e] = cycle.result.edgeChosen[e];
        }
    }
    for (int i = 0; i < cycleSteps.size(); i++)
    {
        cycle.steps.add(*cycleSteps.get(i));
    }
    referenceAnswer = "BFS order: " + orderList(graph, bfs.result.order, bfs.result.orderCount) + ". DFS order: " +
                      orderList(graph, dfs.result.order, dfs.result.orderCount) + ". Components: " +
                      to_string(comps.result.componentCount) + ". Cycle: " +
                      (cycle.result.flag ? edgeList(graph, cycle.result.edgeChosen) : string("none")) + ".";
}

void MissionSession::buildDijkstra()
{
    const Graph& graph = level->graphA;
    MissionPhase& plan = addPhase("Plan the escape (Dijkstra)",
        "Settle districts one at a time. Each time, click the unsettled district with the smallest tentative distance.", "STEPS", 0);
    plan.algorithm = "DIJKSTRA";
    paths.dijkstra(graph, level->source, &plan.preferred, true, plan.result, &plan.steps);
    MissionPhase& run = addPhase("Run for the Airfield",
        "Walk your escape: click a neighbouring district to move along a street. Every street adds its cost to the heat!", "ROUTE", 0);
    run.steps.add(*plan.steps.last());
    int path[Graph::MAX_V];
    int length = paths.buildPath(plan.result, level->source, level->target, path, Graph::MAX_V);
    referenceAnswer = "Shortest route: " + orderList(graph, path, length) + " with cost " +
                      to_string(plan.result.dist[level->target]) + ". Heat capacity = ceil(1.5 x " +
                      to_string(level->expectCost) + ") + 2 = " + to_string(score.getCapacity()) + ".";
}

void MissionSession::buildBellmanFord()
{
    const Graph& graph = level->graphA;
    MissionPhase& first = addPhase("Relax the toll roads",
        "Pass 1: decide for every road whether relaxing it improves a distance. Later passes run with Step / Run.", "STEPS", 0);
    paths.bellmanFord(graph, level->source, true, true, first.result, &first.steps);
    bool someUnreachable = false;
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        if (first.result.dist[v] >= Graph::INF)
        {
            someUnreachable = true;
        }
    }
    if (someUnreachable && first.steps.size() > 0)
    {
        addDecisionCopy(first, *first.steps.last(), "CHOICE",
                        "The cursed loop in the south has a NEGATIVE total toll, yet no negative cycle was reported. Why?",
                        "Look at the dist values of the loop's districts.",
                        "Bellman-Ford only detects negative cycles that are reachable from the source.");
        first.steps.last()->options[0] = "The loop cannot be reached from the Vault";
        first.steps.last()->options[1] = "Bellman-Ford ignores negative tolls";
        first.steps.last()->options[2] = "It needs more than V-1 passes";
        first.steps.last()->optionCount = 3;
        first.steps.last()->correctOption = 0;
    }
    if (level->hasGraphB)
    {
        MissionPhase& trap = addPhase("The trap springs",
            "A new road opens from the Ferry into the cursed loop. Run the passes again and catch the negative cycle.", "STEPS", 1);
        paths.bellmanFord(level->graphB, level->source, false, true, trap.result, &trap.steps);
        string loop = "";
        for (int i = 0; i < trap.result.cycleCount; i++)
        {
            loop += level->graphB.getVertex(trap.result.cycle[i]).label + " > ";
        }
        if (trap.result.cycleCount > 0)
        {
            loop += level->graphB.getVertex(trap.result.cycle[0]).label;
        }
        referenceAnswer = "Cheapest toll route cost " + to_string(first.result.dist[level->target]) +
                          ", no reachable negative cycle. After the trap road opens, negative cycle " + loop +
                          " (weight " + to_string(trap.result.totalValue) + ").";
    }
}

void MissionSession::buildKruskal()
{
    const Graph& graph = level->graphA;
    MissionPhase& phase = addPhase("Dig the tunnels (Kruskal)",
        "Tunnels arrive in non-decreasing weight order. Accept a tunnel only if it joins two different groups.", "STEPS", 0);
    trees.kruskal(graph, true, phase.result, &phase.steps);
    referenceAnswer = "Minimum spanning tree: " + edgeList(graph, phase.result.edgeChosen) + ". Total weight " +
                      to_string(phase.result.totalValue) + ".";
}

void MissionSession::buildPrim()
{
    const Graph& graph = level->graphA;
    MissionPhase& phase = addPhase("Run the power lines (Prim)",
        "Grow the powered tree from the Vault. Each turn click the cheapest street that crosses to a dark chamber.", "STEPS", 0);
    phase.algorithm = "PRIM";
    trees.prim(graph, level->source, &phase.preferred, true, phase.result, &phase.steps);
    referenceAnswer = "Minimum spanning tree: " + edgeList(graph, phase.result.edgeChosen) + ". Total weight " +
                      to_string(phase.result.totalValue) + ".";
}

void MissionSession::buildKahn()
{
    MissionPhase& plan = addPhase("Plan the heist (Kahn)",
        "Click any ready task (in-degree 0) to schedule it. Removing it frees the tasks that waited for it.", "STEPS", 0);
    plan.algorithm = "KAHN";
    orders.kahn(level->graphA, &plan.preferred, true, plan.result, &plan.steps);
    referenceAnswer = "One valid order: " + orderList(level->graphA, plan.result.order, plan.result.orderCount) + ".";
    if (level->hasGraphB)
    {
        MissionPhase& change = addPhase("The goblin's new rule",
            "A new dependency was added. Schedule again - and report it if no valid order exists.", "STEPS", 1);
        change.algorithm = "KAHN";
        orders.kahn(level->graphB, &change.preferred, true, change.result, &change.steps);
        string loop = "";
        for (int i = 0; i < change.result.cycleCount; i++)
        {
            loop += level->graphB.getVertex(change.result.cycle[i]).label + " > ";
        }
        if (change.result.cycleCount > 0)
        {
            loop += level->graphB.getVertex(change.result.cycle[0]).label;
        }
        referenceAnswer += " With the new rule no order exists: directed cycle " + loop + ".";
    }
}

void MissionSession::buildBipartite()
{
    const Graph& graph = level->graphA;
    MissionPhase& teams = addPhase("Split the crew",
        "BFS colours the crew. For each newly met member, choose the team that keeps rivals apart.", "STEPS", 0);
    orders.bipartite(graph, true, false, teams.result, &teams.steps);
    bool crimson[Graph::MAX_V];
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        crimson[v] = teams.result.color[v] == 0;
    }
    bool azure[Graph::MAX_V];
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        azure[v] = teams.result.color[v] == 1;
    }
    referenceAnswer = "Crimson: " + vertexList(graph, crimson) + ". Azure: " + vertexList(graph, azure) + ".";
    if (level->hasGraphB)
    {
        MissionPhase& grudge = addPhase("A new grudge",
            "A new rivalry appears. Run the colouring again and catch the conflict when it happens.", "STEPS", 1);
        orders.bipartite(level->graphB, false, true, grudge.result, &grudge.steps);
        string loop = "";
        for (int i = 0; i < grudge.result.cycleCount; i++)
        {
            if (i > 0)
            {
                loop += " - ";
            }
            loop += level->graphB.getVertex(grudge.result.cycle[i]).label;
        }
        referenceAnswer += " New grudge " + level->graphB.edgeName(grudge.result.witnessEdge) + " creates odd cycle " + loop +
                           ": not bipartite.";
    }
}

void MissionSession::buildCuts()
{
    const Graph& graph = level->graphA;
    MissionPhase& scan = addPhase("Low-link scan",
        "Step through the DFS and update low at every back street. You will need the disc / low table next.", "STEPS", 0);
    cuts.findBridgesAndCutVertices(graph, false, true, scan.result, &scan.steps);
    AlgoStep base = *scan.steps.last();

    MissionPhase& halls = addPhase("Mark the weak halls",
        "Select every articulation point, then Confirm. Rule: low[child] >= disc[u] (or a root with 2+ children).", "STEPS", 0);
    addDecisionCopy(halls, base, "MULTI_VERTEX", "Select EVERY articulation point (a hall whose loss splits the castle), then Confirm.",
                    "Non-root u is a cut hall if some DFS child v has low[v] >= disc[u].",
                    "Articulation points: " + vertexList(graph, scan.result.vertexMarked) + ".");
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        halls.steps.last()->acceptVertex[v] = scan.result.vertexMarked[v];
    }
    AlgoStep revealHalls = base;
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        if (scan.result.vertexMarked[v])
        {
            revealHalls.vertexState[v] = AlgoStep::REJECTED;
        }
    }
    addInfoCopy(halls, revealHalls, "CUT_VERTEX", "Weak halls found: " + vertexList(graph, scan.result.vertexMarked) + ".");

    MissionPhase& corridors = addPhase("Mark the weak corridors",
        "Select every bridge, then Confirm. Rule: tree street (u, v) is a bridge when low[v] > disc[u].", "STEPS", 0);
    addDecisionCopy(corridors, revealHalls, "MULTI_EDGE", "Select EVERY bridge (a corridor whose loss splits the castle), then Confirm.",
                    "A tree street u-v is a bridge when low[v] > disc[u]: v's subtree has no other way back.",
                    "Bridges: " + edgeList(graph, scan.result.edgeChosen) + ".");
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        corridors.steps.last()->acceptEdge[e] = scan.result.edgeChosen[e];
    }
    StepList revealSteps;
    AlgoResult revealResult;
    cuts.findBridgesAndCutVertices(graph, true, false, revealResult, &revealSteps);
    corridors.steps.add(*revealSteps.last());
    referenceAnswer = "Articulation points: " + vertexList(graph, scan.result.vertexMarked) + ". Bridges: " +
                      edgeList(graph, scan.result.edgeChosen) + ".";
}

void MissionSession::buildFlow()
{
    const Graph& graph = level->graphA;
    MissionPhase& augment = addPhase("Push the crew through (Edmonds-Karp)",
        "BFS finds the shortest augmenting path. Click its bottleneck street each time.", "STEPS", 0);
    flows.edmondsKarp(graph, level->source, level->target, true, augment.result, &augment.steps);
    AlgoStep cutStep = *augment.steps.last();
    augment.steps.removeLast();
    AlgoStep base = *augment.steps.last();
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        base.vertexState[v] = AlgoStep::UNSEEN;
    }
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        base.edgeState[e] = AlgoStep::UNSEEN;
    }
    base.clearItems("", false, false);
    MissionPhase& cutPhase = addPhase("Prove it: the minimum cut",
        "Select the streets of the minimum cut, then Confirm. Their capacities must add up to the maximum flow.", "STEPS", 0);
    addDecisionCopy(cutPhase, base, "MULTI_EDGE", "Max flow = " + to_string(augment.result.totalValue) +
                    ". Select EVERY street of the minimum cut (full streets leaving the districts BFS can still reach), then Confirm.",
                    "BFS from the Vault in the residual graph stops at full streets - those form the cut.",
                    "Minimum cut: " + edgeList(graph, augment.result.edgeChosen) + ".");
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        cutPhase.steps.last()->acceptEdge[e] = augment.result.edgeChosen[e];
    }
    cutPhase.steps.add(cutStep);
    referenceAnswer = "Maximum flow " + to_string(augment.result.totalValue) + ". Minimum cut: " +
                      edgeList(graph, augment.result.edgeChosen) + " (same capacity).";
}

void MissionSession::rebuildPhase(int index)
{
    MissionPhase& phase = phases[index];
    const Graph& graph = (phase.graphIndex == 1 && level->hasGraphB) ? level->graphB : level->graphA;
    phase.steps.clear();
    if (phase.algorithm == "DIJKSTRA")
    {
        paths.dijkstra(graph, level->source, &phase.preferred, true, phase.result, &phase.steps);
    }
    else if (phase.algorithm == "PRIM")
    {
        trees.prim(graph, level->source, &phase.preferred, true, phase.result, &phase.steps);
    }
    else if (phase.algorithm == "KAHN")
    {
        orders.kahn(graph, &phase.preferred, true, phase.result, &phase.steps);
    }
    if (index + 1 < phaseCount && phases[index + 1].kind == "ROUTE")
    {
        phases[index + 1].steps.clear();
        phases[index + 1].steps.add(*phase.steps.last());
    }
}

void MissionSession::enterPhase()
{
    clearSelection();
    feedback = phases[phaseIndex].intro;
    feedbackKind = "INFO";
    if (phases[phaseIndex].kind == "ROUTE")
    {
        setupRoute();
    }
}

void MissionSession::setupRoute()
{
    const Graph& graph = currentGraph();
    routeStep = *phases[phaseIndex].steps.get(0);
    playerVertex = level->source;
    route[0] = playerVertex;
    routeLength = 1;
    score.setRouteCost(0);
    optimalLength = 0;
    if (phaseIndex > 0)
    {
        optimalLength = paths.buildPath(phases[phaseIndex - 1].result, level->source, level->target, optimalRoute, Graph::MAX_V);
    }
    for (int v = 0; v < graph.getVertexCount(); v++)
    {
        if (routeStep.vertexState[v] != AlgoStep::REJECTED)
        {
            routeStep.vertexState[v] = AlgoStep::VISITED;
        }
    }
    refreshRouteStep();
}

void MissionSession::refreshRouteStep()
{
    const Graph& graph = currentGraph();
    int n = graph.getVertexCount();
    for (int e = 0; e < graph.getEdgeCount(); e++)
    {
        routeStep.edgeState[e] = AlgoStep::UNSEEN;
    }
    for (int v = 0; v < n; v++)
    {
        if (routeStep.vertexState[v] == AlgoStep::FRONTIER || routeStep.vertexState[v] == AlgoStep::CURRENT ||
            routeStep.vertexState[v] == AlgoStep::ACCEPTED)
        {
            routeStep.vertexState[v] = AlgoStep::VISITED;
        }
    }
    routeStep.outputName = "Your route";
    routeStep.outputIsEdges = false;
    routeStep.outputCount = 0;
    for (int i = 0; i < routeLength; i++)
    {
        routeStep.addOutput(route[i]);
        routeStep.vertexState[route[i]] = AlgoStep::ACCEPTED;
        if (i + 1 < routeLength)
        {
            int e = graph.findEdge(route[i], route[i + 1]);
            if (e != -1)
            {
                routeStep.edgeState[e] = AlgoStep::ACCEPTED;
            }
        }
    }
    AdjNode* walker = graph.getAdjacency(playerVertex);
    while (walker != NULL)
    {
        if (routeStep.edgeState[walker->edgeId] != AlgoStep::ACCEPTED)
        {
            routeStep.edgeState[walker->edgeId] = AlgoStep::FRONTIER;
        }
        if (routeStep.vertexState[walker->neighbor] != AlgoStep::ACCEPTED)
        {
            routeStep.vertexState[walker->neighbor] = AlgoStep::FRONTIER;
        }
        walker = walker->next;
    }
    routeStep.vertexState[playerVertex] = AlgoStep::CURRENT;
    routeStep.currentVertex = playerVertex;
    routeStep.currentEdge = -1;
    routeStep.clearItems("", false, false);
    routeStep.clearDecision();
    routeStep.decision = "ROUTE";
    routeStep.prompt = "Click a neighbouring district (blue) to move. Reach " + graph.getVertex(level->target).label + ".";
    routeStep.hint = "Follow the parent links of the settled distances: the dist column tells you the cheapest cost.";
    routeStep.action = "ROUTE";
    routeStep.message = "Rook is at " + graph.getVertex(playerVertex).label + ". Route cost so far: " +
                        to_string(score.getRouteCost()) + ".";
    routeStep.counterText = "Route cost " + to_string(score.getRouteCost()) + "  |  optimal " + to_string(level->expectCost);
}

void MissionSession::eventForStep()
{
    const AlgoStep* step = currentStep();
    if (step == NULL)
    {
        return;
    }
    string action = step->action;
    if (step->isDecision())
    {
        pushEvent("DECIDE");
    }
    else if (action == "RELAX" || action == "DISCOVER" || action == "COLOR" || action == "DECREMENT")
    {
        pushEvent("RELAX");
    }
    else if (action == "ACCEPT" || action == "ADD" || action == "SETTLE" || action == "OUTPUT")
    {
        pushEvent("ACCEPT");
    }
    else if (action == "REJECT" || action == "STALE" || action == "SKIP")
    {
        pushEvent("REJECT");
    }
    else if (action == "AUGMENT")
    {
        pushEvent("FLOW");
    }
    else if (action == "NEGATIVE_CYCLE" || action == "CYCLE" || action == "CONFLICT" || action == "BACK_EDGE" ||
             action == "STILL_RELAXES" || action == "BRIDGE" || action == "CUT_VERTEX" || action == "MIN_CUT")
    {
        pushEvent("ALERT");
    }
    else
    {
        pushEvent("STEP");
    }
}

bool MissionSession::advance()
{
    if (!started || finished)
    {
        return false;
    }
    MissionPhase& phase = phases[phaseIndex];
    if (phase.kind == "ROUTE")
    {
        feedback = "Click a neighbouring district to move Rook.";
        feedbackKind = "INFO";
        return false;
    }
    if (isWaiting())
    {
        feedback = "Decision needed: " + currentStep()->prompt;
        feedbackKind = "INFO";
        pushEvent("BLOCKED");
        return false;
    }
    if (stepIndex + 1 < phase.steps.size())
    {
        stepIndex++;
        eventForStep();
        return true;
    }
    if (phaseIndex + 1 < phaseCount)
    {
        phaseIndex++;
        stepIndex = 0;
        answeredStep = -1;
        enterPhase();
        pushEvent("PHASE");
        return true;
    }
    finishMission();
    return true;
}

bool MissionSession::autoStep()
{
    if (!started || finished)
    {
        return false;
    }
    if (isRoutePhase())
    {
        const Graph& graph = currentGraph();
        AlgoResult fromHere;
        paths.dijkstra(graph, playerVertex, NULL, false, fromHere, NULL);
        int path[Graph::MAX_V];
        int length = paths.buildPath(fromHere, playerVertex, level->target, path, Graph::MAX_V);
        if (length < 2)
        {
            return false;
        }
        score.markAssisted();
        answerVertex(path[1]);
        return true;
    }
    if (isWaiting())
    {
        autoAnswer();
        return true;
    }
    return advance();
}

void MissionSession::autoAnswer()
{
    if (!isWaiting())
    {
        return;
    }
    const AlgoStep* step = currentStep();
    score.markAssisted();
    string decision = step->decision;
    int value = step->expected;
    if (decision == "PICK_VERTEX")
    {
        if (value < 0 || !step->acceptVertex[value])
        {
            for (int v = 0; v < Graph::MAX_V; v++)
            {
                if (step->acceptVertex[v])
                {
                    value = v;
                    break;
                }
            }
        }
    }
    else if (decision == "PICK_EDGE")
    {
        if (value < 0 || !step->acceptEdge[value])
        {
            for (int e = 0; e < Graph::MAX_E; e++)
            {
                if (step->acceptEdge[e])
                {
                    value = e;
                    break;
                }
            }
        }
    }
    else if (decision == "CHOICE")
    {
        value = step->correctOption;
    }
    else if (decision == "MULTI_VERTEX" || decision == "MULTI_EDGE")
    {
        for (int v = 0; v < Graph::MAX_V; v++)
        {
            selectedVertex[v] = step->acceptVertex[v];
        }
        for (int e = 0; e < Graph::MAX_E; e++)
        {
            selectedEdge[e] = step->acceptEdge[e];
        }
        value = -1;
    }
    string explanation = step->explanation;
    decisionsCorrect--;
    handleCorrect(value);
    feedback = "Run answered for you: " + explanation;
}

void MissionSession::handleCorrect(int choiceValue)
{
    MissionPhase& phase = phases[phaseIndex];
    const AlgoStep* step = currentStep();
    decisionsCorrect++;
    bool tieChoice = false;
    if (phase.algorithm != "" && (step->decision == "PICK_VERTEX" || step->decision == "PICK_EDGE") &&
        choiceValue != step->expected && choiceValue >= 0)
    {
        string action = "SETTLE";
        if (phase.algorithm == "PRIM")
        {
            action = "ADD";
        }
        else if (phase.algorithm == "KAHN")
        {
            action = "OUTPUT";
        }
        phase.preferred.clear();
        for (int i = 0; i < stepIndex; i++)
        {
            const AlgoStep* old = phase.steps.get(i);
            if (old->action == action)
            {
                if (phase.algorithm == "PRIM")
                {
                    phase.preferred.add(old->currentEdge);
                }
                else
                {
                    phase.preferred.add(old->currentVertex);
                }
            }
        }
        phase.preferred.add(choiceValue);
        rebuildPhase(phaseIndex);
        tieChoice = true;
        step = currentStep();
    }
    feedback = "Correct! " + step->explanation;
    if (tieChoice)
    {
        feedback += " Your choice is equally valid - the algorithm continues from it.";
    }
    feedbackKind = "GOOD";
    answeredStep = stepIndex;
    clearSelection();
    pushEvent("CORRECT");
    advance();
}

void MissionSession::handleWrong(const string& detail)
{
    score.addMistake();
    feedback = detail + "  Hint: " + currentStep()->hint;
    feedbackKind = "BAD";
    pushEvent("WRONG");
    if (score.isExhausted())
    {
        failMission("The alarm is at full heat - the Warden has found Rook!");
    }
}

void MissionSession::answerVertex(int v)
{
    if (!started || finished)
    {
        return;
    }
    const Graph& graph = currentGraph();
    if (!graph.validVertex(v))
    {
        return;
    }
    if (isRoutePhase())
    {
        if (v == playerVertex)
        {
            feedback = "Rook is already at " + graph.getVertex(v).label + ".";
            feedbackKind = "INFO";
            return;
        }
        int e = graph.findEdge(playerVertex, v);
        if (e == -1)
        {
            feedback = "No street joins " + graph.getVertex(playerVertex).label + " and " + graph.getVertex(v).label +
                       ". Pick a blue neighbour.";
            feedbackKind = "INFO";
            pushEvent("BLOCKED");
            return;
        }
        int cost = graph.getEdge(e).weight;
        score.addTravel(cost);
        if (routeLength < MAX_ROUTE)
        {
            route[routeLength] = v;
            routeLength++;
        }
        playerVertex = v;
        pushEvent("MOVE");
        refreshRouteStep();
        feedback = "Moved to " + graph.getVertex(v).label + " (+" + to_string(cost) + " heat).";
        feedbackKind = "INFO";
        if (score.isExhausted())
        {
            failMission("The heat passed its limit - the Warden caught Rook on the road!");
            return;
        }
        if (v == level->target)
        {
            decisionsCorrect++;
            finishMission();
        }
        return;
    }
    if (!isWaiting())
    {
        feedback = "Press Step (Space) to continue.";
        feedbackKind = "INFO";
        return;
    }
    const AlgoStep* step = currentStep();
    if (step->decision == "PICK_VERTEX")
    {
        if (step->acceptVertex[v])
        {
            handleCorrect(v);
        }
        else
        {
            handleWrong(graph.getVertex(v).label + " is not the right choice.");
        }
    }
    else if (step->decision == "MULTI_VERTEX")
    {
        selectedVertex[v] = !selectedVertex[v];
        pushEvent("SELECT");
    }
    else if (step->decision == "CHOICE")
    {
        feedback = "Use the answer buttons for this question.";
        feedbackKind = "INFO";
    }
    else
    {
        feedback = "This decision needs a street - click a line, not a district.";
        feedbackKind = "INFO";
    }
}

void MissionSession::answerEdge(int e)
{
    if (!started || finished || isRoutePhase())
    {
        return;
    }
    const Graph& graph = currentGraph();
    if (!graph.validEdge(e))
    {
        return;
    }
    if (!isWaiting())
    {
        feedback = "Press Step (Space) to continue.";
        feedbackKind = "INFO";
        return;
    }
    const AlgoStep* step = currentStep();
    if (step->decision == "PICK_EDGE")
    {
        if (step->acceptEdge[e])
        {
            handleCorrect(e);
        }
        else
        {
            handleWrong("Street " + graph.edgeName(e) + " is not the right choice.");
        }
    }
    else if (step->decision == "MULTI_EDGE")
    {
        selectedEdge[e] = !selectedEdge[e];
        pushEvent("SELECT");
    }
    else if (step->decision == "CHOICE")
    {
        feedback = "Use the answer buttons for this question.";
        feedbackKind = "INFO";
    }
    else
    {
        feedback = "This decision needs a district - click a circle, not a street.";
        feedbackKind = "INFO";
    }
}

void MissionSession::answerOption(int option)
{
    if (!isWaiting())
    {
        return;
    }
    const AlgoStep* step = currentStep();
    if (step->decision != "CHOICE" || option < 0 || option >= step->optionCount)
    {
        return;
    }
    if (option == step->correctOption)
    {
        handleCorrect(option);
    }
    else
    {
        handleWrong("\"" + step->options[option] + "\" is not right.");
    }
}

void MissionSession::confirmSelection()
{
    if (!isWaiting())
    {
        return;
    }
    const AlgoStep* step = currentStep();
    const Graph& graph = currentGraph();
    if (step->decision == "MULTI_VERTEX")
    {
        int right = 0;
        int missing = 0;
        int extra = 0;
        for (int v = 0; v < graph.getVertexCount(); v++)
        {
            if (step->acceptVertex[v] && selectedVertex[v])
            {
                right++;
            }
            else if (step->acceptVertex[v])
            {
                missing++;
            }
            else if (selectedVertex[v])
            {
                extra++;
            }
        }
        if (missing == 0 && extra == 0)
        {
            handleCorrect(-1);
        }
        else
        {
            handleWrong(to_string(right) + " right, " + to_string(missing) + " missing, " + to_string(extra) + " wrong.");
        }
    }
    else if (step->decision == "MULTI_EDGE")
    {
        int right = 0;
        int missing = 0;
        int extra = 0;
        for (int e = 0; e < graph.getEdgeCount(); e++)
        {
            if (step->acceptEdge[e] && selectedEdge[e])
            {
                right++;
            }
            else if (step->acceptEdge[e])
            {
                missing++;
            }
            else if (selectedEdge[e])
            {
                extra++;
            }
        }
        if (missing == 0 && extra == 0)
        {
            handleCorrect(-1);
        }
        else
        {
            handleWrong(to_string(right) + " right, " + to_string(missing) + " missing, " + to_string(extra) + " wrong.");
        }
    }
}

void MissionSession::clearSelection()
{
    for (int v = 0; v < Graph::MAX_V; v++)
    {
        selectedVertex[v] = false;
    }
    for (int e = 0; e < Graph::MAX_E; e++)
    {
        selectedEdge[e] = false;
    }
}

void MissionSession::runValidation()
{
    report.clear();
    const Graph& a = level->graphA;
    const Graph& b = level->graphB;
    int source = level->source;
    int target = level->target;
    string type = level->type;
    if (type == "MAP_CITY")
    {
        validator.checkRepresentations(a, phases[0].result.totalValue, report);
    }
    else if (type == "SCOUT")
    {
        validator.checkTraversal(a, source, phases[0].result, "BFS", report);
        validator.checkTraversal(a, source, phases[1].result, "DFS", report);
        validator.checkComponents(a, phases[2].result, level->expectCount, report);
        validator.checkCycle(a, phases[3].result, level->expectCycleA, report);
    }
    else if (type == "DIJKSTRA")
    {
        validator.checkShortestPaths(a, source, target, phases[0].result, level->expectCost, report);
        if (!failed)
        {
            validator.checkRoute(a, route, routeLength, source, target, phases[0].result.dist[target], report);
        }
    }
    else if (type == "BELLMAN_FORD")
    {
        report.setPrefix("Roads: ");
        validator.checkBellmanFord(a, source, phases[0].result, level->expectCycleA, report);
        report.add("Bellman-Ford: toll route matches reference", phases[0].result.dist[target] == level->expectCost,
                   "dist to target = " + to_string(phases[0].result.dist[target]) + ", reference " + to_string(level->expectCost));
        if (level->hasGraphB && phaseCount > 1)
        {
            report.setPrefix("Trap: ");
            validator.checkBellmanFord(b, source, phases[1].result, level->expectCycleB, report);
        }
    }
    else if (type == "KRUSKAL")
    {
        AlgoResult other;
        trees.prim(a, source, NULL, false, other, NULL);
        validator.checkSpanningTree(a, phases[0].result, other.totalValue, level->expectTree, "Kruskal", report);
    }
    else if (type == "PRIM")
    {
        AlgoResult other;
        trees.kruskal(a, false, other, NULL);
        validator.checkSpanningTree(a, phases[0].result, other.totalValue, level->expectTree, "Prim", report);
    }
    else if (type == "KAHN")
    {
        report.setPrefix("Plan: ");
        validator.checkTopologicalOrder(a, phases[0].result, level->expectCycleA, report);
        if (level->hasGraphB && phaseCount > 1)
        {
            report.setPrefix("New rule: ");
            validator.checkTopologicalOrder(b, phases[1].result, level->expectCycleB, report);
        }
    }
    else if (type == "BIPARTITE")
    {
        report.setPrefix("Crew: ");
        validator.checkBipartite(a, phases[0].result, !level->expectCycleA, report);
        if (level->hasGraphB && phaseCount > 1)
        {
            report.setPrefix("Grudge: ");
            validator.checkBipartite(b, phases[1].result, !level->expectCycleB, report);
        }
    }
    else if (type == "CUTS")
    {
        validator.checkCuts(a, phases[0].result, report);
        report.add("Articulation points: matches reference", phases[0].result.totalValue == level->expectCount,
                   to_string(phases[0].result.totalValue) + " found, reference " + to_string(level->expectCount));
    }
    else if (type == "FLOW")
    {
        validator.checkFlow(a, source, target, phases[0].result, level->expectFlow, report);
    }
}

void MissionSession::finishMission()
{
    runValidation();
    bool valid = report.allPassed();
    if (isRoutePhase() && playerVertex != level->target)
    {
        valid = false;
    }
    stars = score.computeStars(valid);
    finished = true;
    if (stars > 0)
    {
        feedback = "Mission complete! " + score.starReason(valid);
        feedbackKind = "GOOD";
        pushEvent("COMPLETE");
    }
    else
    {
        failed = true;
        feedback = "Mission failed. " + score.starReason(valid);
        feedbackKind = "BAD";
        pushEvent("CAUGHT");
    }
}

void MissionSession::failMission(const string& reason)
{
    runValidation();
    finished = true;
    failed = true;
    stars = 0;
    feedback = reason;
    feedbackKind = "BAD";
    pushEvent("CAUGHT");
}

bool MissionSession::isStarted() const
{
    return started;
}

bool MissionSession::isFinished() const
{
    return finished;
}

bool MissionSession::isFailed() const
{
    return failed;
}

bool MissionSession::isWaiting() const
{
    if (!started || finished || isRoutePhase())
    {
        return false;
    }
    const AlgoStep* step = currentStep();
    return step != NULL && step->isDecision() && answeredStep != stepIndex;
}

bool MissionSession::isRoutePhase() const
{
    return started && phases[phaseIndex].kind == "ROUTE";
}

bool MissionSession::isAtLastStep() const
{
    if (!started || finished)
    {
        return false;
    }
    return phaseIndex == phaseCount - 1 && stepIndex == phases[phaseIndex].steps.size() - 1 && !isWaiting() && !isRoutePhase();
}

const AlgoStep* MissionSession::currentStep() const
{
    if (!started && phaseCount == 0)
    {
        return NULL;
    }
    if (phases[phaseIndex].kind == "ROUTE")
    {
        return &routeStep;
    }
    return phases[phaseIndex].steps.get(stepIndex);
}

const Graph& MissionSession::currentGraph() const
{
    if (level == NULL)
    {
        return emptyGraph;
    }
    if (phases[phaseIndex].graphIndex == 1 && level->hasGraphB)
    {
        return level->graphB;
    }
    return level->graphA;
}

const LevelData* MissionSession::getLevel() const
{
    return level;
}

string MissionSession::currentDecision() const
{
    if (isRoutePhase() && !finished)
    {
        return "ROUTE";
    }
    if (!isWaiting())
    {
        return "";
    }
    return currentStep()->decision;
}

int MissionSession::getPhaseIndex() const
{
    return phaseIndex;
}

int MissionSession::getPhaseCount() const
{
    return phaseCount;
}

string MissionSession::getPhaseTitle(int index) const
{
    if (index < 0 || index >= phaseCount)
    {
        return "";
    }
    return phases[index].title;
}

string MissionSession::getPhaseIntro() const
{
    return phases[phaseIndex].intro;
}

int MissionSession::getStepIndex() const
{
    return stepIndex;
}

int MissionSession::getStepCount() const
{
    return phases[phaseIndex].steps.size();
}

bool MissionSession::isVertexSelected(int v) const
{
    return v >= 0 && v < Graph::MAX_V && selectedVertex[v];
}

bool MissionSession::isEdgeSelected(int e) const
{
    return e >= 0 && e < Graph::MAX_E && selectedEdge[e];
}

int MissionSession::getPlayerVertex() const
{
    return playerVertex;
}

int MissionSession::getRouteLength() const
{
    return routeLength;
}

int MissionSession::getRouteVertex(int index) const
{
    if (index < 0 || index >= routeLength)
    {
        return -1;
    }
    return route[index];
}

string MissionSession::getFeedback() const
{
    return feedback;
}

string MissionSession::getFeedbackKind() const
{
    return feedbackKind;
}

const ScoreManager& MissionSession::getScore() const
{
    return score;
}

const ValidationReport& MissionSession::getReport() const
{
    return report;
}

int MissionSession::getStars() const
{
    return stars;
}

string MissionSession::getReferenceAnswer() const
{
    return referenceAnswer;
}

int MissionSession::getDecisionsTotal() const
{
    return decisionsTotal;
}

int MissionSession::getDecisionsCorrect() const
{
    return decisionsCorrect;
}
