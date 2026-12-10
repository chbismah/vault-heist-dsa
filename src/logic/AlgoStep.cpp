#include "AlgoStep.h"

void AlgoStep::reset(int vertices, int edges)
{
    action = "";
    message = "";
    currentVertex = -1;
    currentEdge = -1;
    vertexCount = vertices;
    edgeCount = edges;
    for (int i = 0; i < Graph::MAX_V; i++)
    {
        vertexState[i] = UNSEEN;
        for (int c = 0; c < MAX_COLUMNS; c++)
        {
            column[c][i] = NO_VALUE;
        }
    }
    for (int i = 0; i < Graph::MAX_E; i++)
    {
        edgeState[i] = UNSEEN;
        edgeFlow[i] = 0;
    }
    showFlow = false;
    columnCount = 0;
    for (int c = 0; c < MAX_COLUMNS; c++)
    {
        columnName[c] = "";
        columnIsVertex[c] = false;
    }
    itemsName = "";
    itemCount = 0;
    itemsAreEdges = false;
    itemsHaveKeys = false;
    outputName = "";
    outputCount = 0;
    outputIsEdges = false;
    counterText = "";
    clearDecision();
}

void AlgoStep::clearDecision()
{
    decision = "";
    prompt = "";
    hint = "";
    explanation = "";
    expected = -1;
    optionCount = 0;
    correctOption = -1;
    for (int i = 0; i < Graph::MAX_V; i++)
    {
        acceptVertex[i] = false;
    }
    for (int i = 0; i < Graph::MAX_E; i++)
    {
        acceptEdge[i] = false;
    }
    for (int i = 0; i < MAX_OPTIONS; i++)
    {
        options[i] = "";
    }
}

void AlgoStep::setColumns(int count, const string& first, const string& second, const string& third)
{
    columnCount = count;
    columnName[0] = first;
    columnName[1] = second;
    columnName[2] = third;
}

void AlgoStep::clearItems(const string& name, bool edges, bool keys)
{
    itemsName = name;
    itemsAreEdges = edges;
    itemsHaveKeys = keys;
    itemCount = 0;
}

void AlgoStep::addItem(int value, int key)
{
    if (itemCount < MAX_ITEMS)
    {
        items[itemCount] = value;
        itemKeys[itemCount] = key;
        itemCount++;
    }
}

void AlgoStep::addOutput(int value)
{
    if (outputCount < MAX_ITEMS)
    {
        output[outputCount] = value;
        outputCount++;
    }
}

bool AlgoStep::isDecision() const
{
    return decision != "";
}
