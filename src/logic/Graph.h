#ifndef GRAPH_H
#define GRAPH_H

#include <string>

using namespace std;

struct Vertex
{
    int id;
    string label;
    int x;
    int y;
};

struct Edge
{
    int id;
    int from;
    int to;
    int weight;
    int capacity;
    bool directed;
};

struct AdjNode
{
    int edgeId;
    int neighbor;
    AdjNode* next;
};

class Graph
{
public:
    static const int MAX_V = 16;
    static const int MAX_E = 40;
    static const int INF = 1000000000;

private:
    Vertex vertices[MAX_V];
    Edge edges[MAX_E];
    AdjNode* outHead[MAX_V];
    AdjNode* inHead[MAX_V];
    int vertexCount;
    int edgeCount;
    bool directed;

    void insertSorted(AdjNode*& head, int neighbor, int edgeId);
    void deleteList(AdjNode*& head);

public:
    Graph();
    ~Graph();
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    void clear();
    void copyFrom(const Graph& other);
    void setDirected(bool isDirected);
    bool isDirected() const;

    int addVertex(const string& label, int x, int y);
    int addEdge(int from, int to, int weight, int capacity);

    int getVertexCount() const;
    int getEdgeCount() const;
    bool validVertex(int v) const;
    bool validEdge(int e) const;
    const Vertex& getVertex(int v) const;
    const Edge& getEdge(int e) const;
    AdjNode* getAdjacency(int v) const;
    AdjNode* getIncoming(int v) const;

    int degree(int v) const;
    int inDegree(int v) const;
    int otherEnd(int edgeId, int v) const;
    int findEdge(int from, int to) const;
    int matrixValue(int row, int col) const;
    bool hasNegativeWeight() const;
    int findVertex(const string& label) const;
    int totalWeight() const;
    string edgeName(int e) const;
};

#endif
