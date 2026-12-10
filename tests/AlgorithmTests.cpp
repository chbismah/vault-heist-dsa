#include "AlgorithmTests.h"
#include "../src/logic/IntQueue.h"
#include "../src/logic/IntStack.h"
#include "../src/logic/IntList.h"
#include "../src/logic/MinHeap.h"
#include "../src/logic/UnionFind.h"
#include "../src/logic/StepList.h"
#include "../src/logic/TraversalAlgorithms.h"
#include "../src/logic/PathAlgorithms.h"
#include "../src/logic/SpanningTreeAlgorithms.h"
#include "../src/logic/OrderAlgorithms.h"
#include "../src/logic/CutAlgorithms.h"
#include "../src/logic/FlowAlgorithms.h"
#include "../src/logic/Validator.h"
#include "../src/logic/ValidationReport.h"

AlgorithmTests::AlgorithmTests(TestRunner& testRunner) : runner(testRunner)
{
}

void AlgorithmTests::makeGraph(Graph& graph, bool directed, int vertexCount, const int* data, int edgeCount)
{
    graph.clear();
    graph.setDirected(directed);
    for (int v = 0; v < vertexCount; v++)
    {
        string label = "";
        label += (char)('A' + v);
        graph.addVertex(label, v * 10, 0);
    }
    for (int i = 0; i < edgeCount; i++)
    {
        graph.addEdge(data[i * 3], data[i * 3 + 1], data[i * 3 + 2], data[i * 3 + 2]);
    }
}

string AlgorithmTests::orderText(const Graph& graph, const AlgoResult& result)
{
    string text = "";
    for (int i = 0; i < result.orderCount; i++)
    {
        text += graph.getVertex(result.order[i]).label;
    }
    return text;
}

void AlgorithmTests::runAll()
{
    testContainers();
    testTraversal();
    testComponentsAndCycles();
    testDijkstra();
    testBellmanFord();
    testSpanningTrees();
    testTopological();
    testBipartite();
    testCuts();
    testFlow();
    testStepRecordingFlag();
}

void AlgorithmTests::testContainers()
{
    runner.setGroup("Hand-written containers");
    IntQueue queue(3);
    queue.enqueue(1);
    queue.enqueue(2);
    queue.enqueue(3);
    bool full = !queue.enqueue(4);
    int first = queue.dequeue();
    queue.enqueue(5);
    string order = "";
    while (!queue.isEmpty())
    {
        order += to_string(queue.dequeue());
    }
    runner.check("Queue FIFO with circular wrap", "enqueue 1,2,3 (cap 3), dequeue, enqueue 5", "full, first 1, then 235",
                 string(full ? "full" : "not full") + ", first " + to_string(first) + ", then " + order,
                 full && first == 1 && order == "235");
    runner.checkInt("Queue dequeue on empty", "empty queue", -1, queue.dequeue());

    IntStack stack(4);
    stack.push(7);
    stack.push(8);
    stack.push(9);
    string popped = "";
    while (!stack.isEmpty())
    {
        popped += to_string(stack.pop());
    }
    runner.check("Stack LIFO", "push 7,8,9", "987", popped, popped == "987");

    MinHeap heap(2);
    int keys[8] = {5, 3, 9, 1, 7, 3, 8, 2};
    for (int i = 0; i < 8; i++)
    {
        heap.push(keys[i], i, 0);
    }
    string sorted = "";
    int key = 0;
    int value = 0;
    int tag = 0;
    while (heap.popMin(key, value, tag))
    {
        sorted += to_string(key);
    }
    runner.check("Min-heap pops in order (with growth)", "5 3 9 1 7 3 8 2", "12335789", sorted, sorted == "12335789");

    UnionFind sets(5);
    sets.unite(0, 1);
    sets.unite(3, 4);
    bool joined = sets.sameSet(0, 1) && !sets.sameSet(1, 3);
    bool repeat = sets.unite(1, 0);
    runner.check("Union-Find unite / find", "unite(0,1), unite(3,4)", "3 sets, repeat unite false",
                 to_string(sets.getSetCount()) + " sets, repeat unite " + (repeat ? "true" : "false"),
                 joined && sets.getSetCount() == 3 && !repeat);

    IntList list;
    for (int i = 0; i < 20; i++)
    {
        list.add(i * i);
    }
    list.removeAt(0);
    runner.check("Growing list", "add 20 squares, remove first", "size 19, item[2] = 9",
                 "size " + to_string(list.size()) + ", item[2] = " + to_string(list.get(2)), list.size() == 19 && list.get(2) == 9);
}

void AlgorithmTests::testTraversal()
{
    runner.setGroup("BFS / DFS");
    TraversalAlgorithms traversal;
    Validator validator;
    Graph graph;
    int connected[] = {0, 1, 1, 0, 2, 1, 1, 3, 1, 2, 3, 1, 3, 4, 1};
    makeGraph(graph, false, 5, connected, 5);
    AlgoResult result;
    StepList steps;
    traversal.bfs(graph, 0, false, result, &steps);
    runner.check("BFS order on connected graph", "A-B, A-C, B-D, C-D, D-E from A", "ABCDE", orderText(graph, result),
                 orderText(graph, result) == "ABCDE");
    runner.checkInt("BFS level of E (fewest streets)", "same graph", 3, result.dist[4]);
    ValidationReport report;
    validator.checkTraversal(graph, 0, result, "BFS", report);
    runner.checkBool("BFS passes validator (once, real parents, reachable set)", "same graph", true, report.allPassed());

    traversal.dfs(graph, 0, false, result, &steps);
    runner.check("DFS order on connected graph", "same graph from A", "ABDCE", orderText(graph, result),
                 orderText(graph, result) == "ABDCE");
    report.clear();
    validator.checkTraversal(graph, 0, result, "DFS", report);
    runner.checkBool("DFS passes validator", "same graph", true, report.allPassed());

    int split[] = {0, 1, 1, 2, 3, 1};
    makeGraph(graph, false, 4, split, 2);
    traversal.bfs(graph, 0, false, result, NULL);
    runner.check("BFS on disconnected graph reaches only its part", "A-B, C-D from A", "AB", orderText(graph, result),
                 orderText(graph, result) == "AB");
    report.clear();
    validator.checkTraversal(graph, 0, result, "BFS", report);
    runner.checkBool("Disconnected BFS validated", "A-B, C-D", true, report.allPassed());
    traversal.dfs(graph, 2, false, result, NULL);
    runner.check("DFS on disconnected graph from C", "A-B, C-D from C", "CD", orderText(graph, result),
                 orderText(graph, result) == "CD");

    makeGraph(graph, false, 1, split, 0);
    traversal.bfs(graph, 0, false, result, NULL);
    runner.checkInt("BFS single vertex", "one vertex, no edges", 1, result.orderCount);
    traversal.dfs(graph, 0, false, result, NULL);
    runner.checkInt("DFS single vertex", "one vertex, no edges", 1, result.orderCount);
    traversal.bfs(graph, 5, false, result, NULL);
    runner.checkBool("BFS rejects invalid source", "source 5 in 1-vertex graph", false, result.success);
}

void AlgorithmTests::testComponentsAndCycles()
{
    runner.setGroup("Components / cycle detection");
    TraversalAlgorithms traversal;
    Validator validator;
    Graph graph;
    AlgoResult result;
    int three[] = {0, 1, 1, 2, 3, 1, 3, 4, 1};
    makeGraph(graph, false, 6, three, 3);
    traversal.connectedComponents(graph, result, NULL);
    runner.checkInt("Multiple components", "A-B, C-D, D-E, F alone", 3, result.componentCount);
    ValidationReport report;
    validator.checkComponents(graph, result, 3, report);
    runner.checkBool("Components validated by recount", "same graph", true, report.allPassed());

    int tree[] = {0, 1, 1, 0, 2, 1, 1, 3, 1, 1, 4, 1};
    makeGraph(graph, false, 5, tree, 4);
    traversal.detectCycle(graph, result, NULL);
    runner.checkBool("Tree has no cycle", "tree A-B, A-C, B-D, B-E", false, result.flag);
    report.clear();
    validator.checkCycle(graph, result, false, report);
    runner.checkBool("Tree forest property validated", "same tree", true, report.allPassed());

    int loop[] = {0, 1, 1, 1, 2, 1, 2, 3, 1, 3, 1, 1, 3, 4, 1};
    makeGraph(graph, false, 5, loop, 5);
    traversal.detectCycle(graph, result, NULL);
    runner.checkBool("Graph with a cycle", "A-B, B-C, C-D, D-B, D-E", true, result.flag);
    runner.checkInt("Detected cycle length", "cycle B-C-D", 3, result.cycleCount);
    report.clear();
    validator.checkCycle(graph, result, true, report);
    runner.checkBool("Cycle validated (real streets, back edge on cycle)", "same graph", true, report.allPassed());
}

void AlgorithmTests::testDijkstra()
{
    runner.setGroup("Dijkstra");
    PathAlgorithms paths;
    Validator validator;
    Graph graph;
    AlgoResult result;
    int data[] = {0, 1, 4, 0, 2, 1, 2, 1, 2, 1, 3, 1, 2, 3, 5, 3, 4, 0};
    makeGraph(graph, false, 6, data, 6);
    paths.dijkstra(graph, 0, NULL, false, result, NULL);
    runner.checkInt("Multiple candidate paths: best A->D", "A-B 4, A-C 1, C-B 2, B-D 1, C-D 5", 4, result.dist[3]);
    runner.checkInt("Zero-weight edge D-E", "D-E weight 0", 4, result.dist[4]);
    runner.checkBool("Unreachable vertex keeps infinity", "F has no streets", true, result.dist[5] >= Graph::INF);
    int path[Graph::MAX_V];
    int length = paths.buildPath(result, 0, 4, path, Graph::MAX_V);
    string route = "";
    for (int i = 0; i < length; i++)
    {
        route += graph.getVertex(path[i]).label;
    }
    runner.check("Reconstructed shortest path A->E", "same graph", "ACBDE", route, route == "ACBDE");
    ValidationReport report;
    validator.checkShortestPaths(graph, 0, 4, result, 4, report);
    runner.checkBool("Dijkstra validated (certificate, path weight, reference)", "same graph", true, report.allPassed());

    int negative[] = {0, 1, 2, 1, 2, -3};
    makeGraph(graph, true, 3, negative, 2);
    paths.dijkstra(graph, 0, NULL, false, result, NULL);
    runner.checkBool("Dijkstra rejects negative weights", "A->B 2, B->C -3", false, result.success);

    makeGraph(graph, false, 6, data, 6);
    paths.dijkstra(graph, 0, NULL, false, result, NULL);
    IntList preferred;
    preferred.add(0);
    AlgoResult again;
    paths.dijkstra(graph, 0, &preferred, false, again, NULL);
    runner.checkInt("Dijkstra with player preference list gives same distances", "preferred = [A]", result.dist[3], again.dist[3]);
}

void AlgorithmTests::testBellmanFord()
{
    runner.setGroup("Bellman-Ford");
    PathAlgorithms paths;
    Validator validator;
    Graph graph;
    AlgoResult result;
    ValidationReport report;
    int noCycle[] = {0, 1, 4, 0, 2, 5, 2, 1, -3, 1, 3, 2};
    makeGraph(graph, true, 4, noCycle, 4);
    paths.bellmanFord(graph, 0, false, false, result, NULL);
    runner.checkInt("Negative edge, no negative cycle: dist B", "A->B 4, A->C 5, C->B -3, B->D 2", 2, result.dist[1]);
    runner.checkInt("Negative edge, no negative cycle: dist D", "same graph", 4, result.dist[3]);
    runner.checkBool("No negative cycle reported", "same graph", false, result.flag);
    validator.checkBellmanFord(graph, 0, result, false, report);
    runner.checkBool("Bellman-Ford validated (certificate, route weights)", "same graph", true, report.allPassed());

    int reachable[] = {0, 1, 1, 1, 2, -2, 2, 3, 1, 3, 1, -1};
    makeGraph(graph, true, 4, reachable, 4);
    paths.bellmanFord(graph, 0, false, false, result, NULL);
    runner.checkBool("Source-reachable negative cycle detected", "A->B 1, B->C -2, C->D 1, D->B -1", true, result.flag);
    runner.checkInt("Negative cycle weight", "B->C->D->B", -2, result.totalValue);
    report.clear();
    validator.checkBellmanFord(graph, 0, result, true, report);
    runner.checkBool("Negative cycle validated (real, negative, reachable)", "same graph", true, report.allPassed());

    int unreachable[] = {0, 1, 3, 2, 3, -5, 3, 2, 1};
    makeGraph(graph, true, 4, unreachable, 3);
    paths.bellmanFord(graph, 0, false, false, result, NULL);
    runner.checkBool("Unreachable negative cycle is NOT reported", "A->B 3; C->D -5, D->C 1 (not reachable)", false, result.flag);
    runner.checkBool("Unreachable vertex keeps infinity", "same graph", true, result.dist[2] >= Graph::INF);
}

void AlgorithmTests::testSpanningTrees()
{
    runner.setGroup("Minimum spanning tree");
    SpanningTreeAlgorithms trees;
    Validator validator;
    Graph graph;
    AlgoResult kruskal;
    AlgoResult prim;
    int data[] = {0, 1, 1, 1, 2, 1, 2, 3, 1, 3, 0, 1, 0, 2, 2, 1, 3, 2, 3, 4, 3};
    makeGraph(graph, false, 5, data, 7);
    trees.kruskal(graph, false, kruskal, NULL);
    trees.prim(graph, 0, NULL, false, prim, NULL);
    runner.checkInt("Kruskal weight with equal weights", "square of 1s, diagonals 2, tail 3", 6, kruskal.totalValue);
    runner.checkInt("Prim weight with equal weights", "same graph", 6, prim.totalValue);
    ValidationReport report;
    validator.checkSpanningTree(graph, kruskal, prim.totalValue, 6, "Kruskal", report);
    runner.checkBool("Kruskal: V-1 edges, connected, acyclic, agrees with Prim", "same graph", true, report.allPassed());
    report.clear();
    validator.checkSpanningTree(graph, prim, kruskal.totalValue, 6, "Prim", report);
    runner.checkBool("Prim: V-1 edges, connected, acyclic, agrees with Kruskal", "same graph", true, report.allPassed());

    int sortData[] = {0, 1, 5, 1, 2, 3, 2, 3, 3, 3, 4, 1};
    makeGraph(graph, false, 5, sortData, 4);
    int sorted[Graph::MAX_E];
    trees.sortEdgesByWeight(graph, sorted);
    string order = "";
    for (int i = 0; i < 4; i++)
    {
        order += to_string(sorted[i]);
    }
    runner.check("Hand-written insertion sort, ties by id", "weights 5,3,3,1", "3120", order, order == "3120");

    int forest[] = {0, 1, 2, 2, 3, 4};
    makeGraph(graph, false, 4, forest, 2);
    trees.kruskal(graph, false, kruskal, NULL);
    runner.checkBool("Disconnected graph: Kruskal reports forest", "A-B, C-D", false, kruskal.success);
    runner.checkInt("Spanning forest weight", "A-B 2, C-D 4", 6, kruskal.totalValue);
    trees.prim(graph, 0, NULL, false, prim, NULL);
    runner.checkBool("Disconnected graph: Prim reports forest", "A-B, C-D", false, prim.success);
    runner.checkInt("Prim forest weight", "A-B 2, C-D 4", 6, prim.totalValue);
}

void AlgorithmTests::testTopological()
{
    runner.setGroup("Topological sort (Kahn)");
    OrderAlgorithms orders;
    Validator validator;
    Graph graph;
    AlgoResult result;
    int dag[] = {0, 2, 1, 1, 2, 1, 2, 3, 1};
    makeGraph(graph, true, 4, dag, 3);
    orders.kahn(graph, NULL, false, result, NULL);
    runner.check("DAG default order", "A->C, B->C, C->D", "ABCD", orderText(graph, result), orderText(graph, result) == "ABCD");
    ValidationReport report;
    validator.checkTopologicalOrder(graph, result, false, report);
    runner.checkBool("Order validated (every arrow forward)", "same DAG", true, report.allPassed());
    IntList preferred;
    preferred.add(1);
    orders.kahn(graph, &preferred, false, result, NULL);
    runner.check("DAG with multiple valid orders (choose B first)", "same DAG", "BACD", orderText(graph, result),
                 orderText(graph, result) == "BACD");
    report.clear();
    validator.checkTopologicalOrder(graph, result, false, report);
    runner.checkBool("Alternative order also validated", "same DAG", true, report.allPassed());

    int cyclic[] = {0, 1, 1, 1, 2, 1, 2, 3, 1, 3, 1, 1};
    makeGraph(graph, true, 4, cyclic, 4);
    orders.kahn(graph, NULL, false, result, NULL);
    runner.checkBool("Directed cycle detected", "A->B, B->C, C->D, D->B", true, result.flag);
    runner.checkInt("Only the acyclic prefix is output", "same graph", 1, result.orderCount);
    report.clear();
    validator.checkTopologicalOrder(graph, result, true, report);
    runner.checkBool("Directed cycle validated", "cycle B->C->D->B", true, report.allPassed());
}

void AlgorithmTests::testBipartite()
{
    runner.setGroup("Bipartite check");
    OrderAlgorithms orders;
    Validator validator;
    Graph graph;
    AlgoResult result;
    ValidationReport report;
    int even[] = {0, 1, 1, 1, 2, 1, 2, 3, 1, 3, 0, 1};
    makeGraph(graph, false, 4, even, 4);
    orders.bipartite(graph, false, false, result, NULL);
    runner.checkBool("Even cycle is bipartite", "square A-B-C-D", true, result.success);
    validator.checkBipartite(graph, result, true, report);
    runner.checkBool("Even cycle colouring validated", "same graph", true, report.allPassed());

    int tree[] = {0, 1, 1, 0, 2, 1, 2, 3, 1};
    makeGraph(graph, false, 4, tree, 3);
    orders.bipartite(graph, false, false, result, NULL);
    runner.checkBool("Tree is bipartite", "A-B, A-C, C-D", true, result.success);

    int odd[] = {0, 1, 1, 1, 2, 1, 2, 3, 1, 3, 4, 1, 4, 0, 1};
    makeGraph(graph, false, 5, odd, 5);
    orders.bipartite(graph, false, false, result, NULL);
    runner.checkBool("Odd cycle is not bipartite", "5-cycle", false, result.success);
    runner.checkInt("Odd cycle proof length", "5-cycle", 5, result.cycleCount);
    report.clear();
    validator.checkBipartite(graph, result, false, report);
    runner.checkBool("Odd cycle proof validated", "5-cycle", true, report.allPassed());
}

void AlgorithmTests::testCuts()
{
    runner.setGroup("Bridges / articulation points");
    CutAlgorithms cuts;
    Validator validator;
    Graph graph;
    AlgoResult result;
    ValidationReport report;
    int path[] = {0, 1, 1, 1, 2, 1, 2, 3, 1};
    makeGraph(graph, false, 4, path, 3);
    cuts.findBridgesAndCutVertices(graph, true, false, result, NULL);
    runner.checkInt("Path graph: inner vertices are cut vertices", "A-B-C-D", 2, result.totalValue);
    runner.checkInt("Path graph: every edge is a bridge", "A-B-C-D", 3, result.componentCount);
    validator.checkCuts(graph, result, report);
    runner.checkBool("Path graph verified by removal + recount", "A-B-C-D", true, report.allPassed());

    int cycle[] = {0, 1, 1, 1, 2, 1, 2, 3, 1, 3, 0, 1};
    makeGraph(graph, false, 4, cycle, 4);
    cuts.findBridgesAndCutVertices(graph, true, false, result, NULL);
    runner.checkInt("Simple cycle: no cut vertex", "square", 0, result.totalValue);
    runner.checkInt("Simple cycle: no bridge", "square", 0, result.componentCount);

    int k4[] = {0, 1, 1, 0, 2, 1, 0, 3, 1, 1, 2, 1, 1, 3, 1, 2, 3, 1};
    makeGraph(graph, false, 4, k4, 6);
    cuts.findBridgesAndCutVertices(graph, true, false, result, NULL);
    runner.checkInt("Complete graph K4: no cut vertex", "K4", 0, result.totalValue);
    report.clear();
    validator.checkCuts(graph, result, report);
    runner.checkBool("K4 verified by removal + recount", "K4", true, report.allPassed());

    int bowtie[] = {0, 1, 1, 1, 2, 1, 2, 0, 1, 2, 3, 1, 3, 4, 1, 4, 2, 1};
    makeGraph(graph, false, 5, bowtie, 6);
    cuts.findBridgesAndCutVertices(graph, true, false, result, NULL);
    runner.checkBool("Bow-tie: shared vertex C is a cut vertex", "two triangles sharing C", true, result.vertexMarked[2]);
    runner.checkInt("Bow-tie: no bridges", "two triangles sharing C", 0, result.componentCount);
}

void AlgorithmTests::testFlow()
{
    runner.setGroup("Maximum flow (Edmonds-Karp)");
    FlowAlgorithms flows;
    Validator validator;
    Graph graph;
    AlgoResult result;
    int clrs[] = {0, 1, 16, 0, 2, 13, 2, 1, 4, 1, 3, 12, 3, 2, 9, 2, 4, 14, 4, 3, 7, 3, 5, 20, 4, 5, 4};
    makeGraph(graph, true, 6, clrs, 9);
    StepList steps;
    flows.edmondsKarp(graph, 0, 5, false, result, &steps);
    runner.checkInt("Classic network with multiple augmenting paths", "CLRS 6-vertex network", 23, result.totalValue);
    int augments = 0;
    for (int i = 0; i < steps.size(); i++)
    {
        if (steps.get(i)->action == "AUGMENT")
        {
            augments++;
        }
    }
    runner.checkBool("More than one augmenting path used", "same network", true, augments >= 2);
    ValidationReport report;
    validator.checkFlow(graph, 0, 5, result, 23, report);
    runner.checkBool("Capacity, conservation and max-flow = min-cut verified", "same network", true, report.allPassed());

    int reverse[] = {0, 1, 1, 0, 3, 1, 1, 2, 1, 3, 2, 1, 1, 4, 1, 2, 5, 1, 4, 5, 1};
    makeGraph(graph, true, 6, reverse, 7);
    flows.edmondsKarp(graph, 0, 5, false, result, &steps);
    runner.checkInt("Network that needs a reverse residual edge", "s-u-v-t, s-x-v, u-y-t", 2, result.totalValue);
    report.clear();
    validator.checkFlow(graph, 0, 5, result, 2, report);
    runner.checkBool("Reverse-edge network verified", "same network", true, report.allPassed());
}

void AlgorithmTests::testStepRecordingFlag()
{
    runner.setGroup("State recording");
    TraversalAlgorithms traversal;
    Graph graph;
    int data[] = {0, 1, 1, 1, 2, 1};
    makeGraph(graph, false, 3, data, 2);
    AlgoResult result;
    StepList steps;
    traversal.bfs(graph, 0, true, result, &steps);
    runner.checkBool("Recording ON produces intermediate states", "BFS on A-B-C", true, steps.size() >= 4);
    traversal.bfs(graph, 0, true, result, NULL);
    runner.checkInt("Recording OFF (NULL list) still gives the result", "BFS on A-B-C", 3, result.orderCount);
}
