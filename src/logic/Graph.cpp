#include "Graph.h"

Graph::Graph()
{
    vertexCount = 0;
    edgeCount = 0;
    directed = false;
    for (int i = 0; i < MAX_V; i++)
    {
        outHead[i] = NULL;
        inHead[i] = NULL;
    }
}

Graph::~Graph()
{
    clear();
}

void Graph::deleteList(AdjNode*& head)
{
    while (head != NULL)
    {
        AdjNode* next = head->next;
        delete head;
        head = next;
    }
}

void Graph::clear()
{
    for (int i = 0; i < MAX_V; i++)
    {
        deleteList(outHead[i]);
        deleteList(inHead[i]);
    }
    vertexCount = 0;
    edgeCount = 0;
}

void Graph::copyFrom(const Graph& other)
{
    clear();
    directed = other.directed;
    for (int v = 0; v < other.vertexCount; v++)
    {
        addVertex(other.vertices[v].label, other.vertices[v].x, other.vertices[v].y);
    }
    for (int e = 0; e < other.edgeCount; e++)
    {
        addEdge(other.edges[e].from, other.edges[e].to, other.edges[e].weight, other.edges[e].capacity);
    }
}

void Graph::setDirected(bool isDirected)
{
    directed = isDirected;
}

bool Graph::isDirected() const
{
    return directed;
}

void Graph::insertSorted(AdjNode*& head, int neighbor, int edgeId)
{
    AdjNode* node = new AdjNode;
    node->edgeId = edgeId;
    node->neighbor = neighbor;
    node->next = NULL;
    if (head == NULL || neighbor < head->neighbor)
    {
        node->next = head;
        head = node;
        return;
    }
    AdjNode* walker = head;
    while (walker->next != NULL && walker->next->neighbor <= neighbor)
    {
        walker = walker->next;
    }
    node->next = walker->next;
    walker->next = node;
}

int Graph::addVertex(const string& label, int x, int y)
{
    if (vertexCount >= MAX_V)
    {
        return -1;
    }
    int id = vertexCount;
    vertices[id].id = id;
    vertices[id].label = label;
    vertices[id].x = x;
    vertices[id].y = y;
    vertexCount++;
    return id;
}

int Graph::addEdge(int from, int to, int weight, int capacity)
{
    if (edgeCount >= MAX_E || !validVertex(from) || !validVertex(to))
    {
        return -1;
    }
    int id = edgeCount;
    edges[id].id = id;
    edges[id].from = from;
    edges[id].to = to;
    edges[id].weight = weight;
    edges[id].capacity = capacity;
    edges[id].directed = directed;
    edgeCount++;
    insertSorted(outHead[from], to, id);
    if (directed)
    {
        insertSorted(inHead[to], from, id);
    }
    else if (from != to)
    {
        insertSorted(outHead[to], from, id);
    }
    return id;
}

int Graph::getVertexCount() const
{
    return vertexCount;
}

int Graph::getEdgeCount() const
{
    return edgeCount;
}

bool Graph::validVertex(int v) const
{
    return v >= 0 && v < vertexCount;
}

bool Graph::validEdge(int e) const
{
    return e >= 0 && e < edgeCount;
}

const Vertex& Graph::getVertex(int v) const
{
    if (!validVertex(v))
    {
        return vertices[0];
    }
    return vertices[v];
}

const Edge& Graph::getEdge(int e) const
{
    if (!validEdge(e))
    {
        return edges[0];
    }
    return edges[e];
}

AdjNode* Graph::getAdjacency(int v) const
{
    if (!validVertex(v))
    {
        return NULL;
    }
    return outHead[v];
}

AdjNode* Graph::getIncoming(int v) const
{
    if (!validVertex(v))
    {
        return NULL;
    }
    return inHead[v];
}

int Graph::degree(int v) const
{
    int count = 0;
    AdjNode* walker = getAdjacency(v);
    while (walker != NULL)
    {
        count++;
        walker = walker->next;
    }
    return count;
}

int Graph::inDegree(int v) const
{
    if (!directed)
    {
        return degree(v);
    }
    int count = 0;
    AdjNode* walker = getIncoming(v);
    while (walker != NULL)
    {
        count++;
        walker = walker->next;
    }
    return count;
}

int Graph::otherEnd(int edgeId, int v) const
{
    if (!validEdge(edgeId))
    {
        return -1;
    }
    if (edges[edgeId].from == v)
    {
        return edges[edgeId].to;
    }
    return edges[edgeId].from;
}

int Graph::findEdge(int from, int to) const
{
    AdjNode* walker = getAdjacency(from);
    while (walker != NULL)
    {
        if (walker->neighbor == to)
        {
            return walker->edgeId;
        }
        walker = walker->next;
    }
    return -1;
}

int Graph::matrixValue(int row, int col) const
{
    if (findEdge(row, col) != -1)
    {
        return 1;
    }
    return 0;
}

bool Graph::hasNegativeWeight() const
{
    for (int e = 0; e < edgeCount; e++)
    {
        if (edges[e].weight < 0)
        {
            return true;
        }
    }
    return false;
}

int Graph::findVertex(const string& label) const
{
    for (int v = 0; v < vertexCount; v++)
    {
        if (vertices[v].label == label)
        {
            return v;
        }
    }
    return -1;
}

int Graph::totalWeight() const
{
    int sum = 0;
    for (int e = 0; e < edgeCount; e++)
    {
        sum += edges[e].weight;
    }
    return sum;
}

string Graph::edgeName(int e) const
{
    if (!validEdge(e))
    {
        return "?";
    }
    string link = " - ";
    if (edges[e].directed)
    {
        link = " -> ";
    }
    return vertices[edges[e].from].label + link + vertices[edges[e].to].label;
}
