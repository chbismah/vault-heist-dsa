#ifndef ALGOSTEP_H
#define ALGOSTEP_H

#include "Graph.h"
#include <string>

using namespace std;

struct AlgoStep
{
    static const int UNSEEN = 0;
    static const int FRONTIER = 1;
    static const int CURRENT = 2;
    static const int VISITED = 3;
    static const int ACCEPTED = 4;
    static const int REJECTED = 5;
    static const int GROUP_A = 6;
    static const int GROUP_B = 7;
    static const int NO_VALUE = -999999;
    static const int MAX_ITEMS = 48;
    static const int MAX_COLUMNS = 3;
    static const int MAX_OPTIONS = 4;

    string action;
    string message;
    int currentVertex;
    int currentEdge;
    int vertexCount;
    int edgeCount;
    int vertexState[Graph::MAX_V];
    int edgeState[Graph::MAX_E];
    int edgeFlow[Graph::MAX_E];
    bool showFlow;

    int columnCount;
    string columnName[MAX_COLUMNS];
    bool columnIsVertex[MAX_COLUMNS];
    int column[MAX_COLUMNS][Graph::MAX_V];

    string itemsName;
    int items[MAX_ITEMS];
    int itemKeys[MAX_ITEMS];
    int itemCount;
    bool itemsAreEdges;
    bool itemsHaveKeys;

    string outputName;
    int output[MAX_ITEMS];
    int outputCount;
    bool outputIsEdges;

    string counterText;

    string decision;
    string prompt;
    string hint;
    bool acceptVertex[Graph::MAX_V];
    bool acceptEdge[Graph::MAX_E];
    int expected;
    string options[MAX_OPTIONS];
    int optionCount;
    int correctOption;
    string explanation;

    void reset(int vertices, int edges);
    void clearDecision();
    void setColumns(int count, const string& first, const string& second, const string& third);
    void clearItems(const string& name, bool edges, bool keys);
    void addItem(int value, int key);
    void addOutput(int value);
    bool isDecision() const;
};

#endif
