#ifndef LEVELDATA_H
#define LEVELDATA_H

#include "Graph.h"
#include <string>

using namespace std;

class LevelData
{
public:
    static const int MAX_LINES = 6;

    string id;
    int act;
    string actName;
    string title;
    string type;
    string conceptName;
    string story;
    string objective;
    string background;
    string complexity;
    string explanation;
    string dialogueSpeaker[MAX_LINES];
    string dialogueText[MAX_LINES];
    int dialogueCount;
    bool showWeights;
    bool showCapacity;
    int source;
    int target;
    int mistakeBudget;
    int focusVertex;
    int pairA;
    int pairB;
    int expectCost;
    int expectCount;
    int expectFlow;
    int expectTree;
    bool expectCycleA;
    bool expectCycleB;
    bool loaded;
    string loadError;
    Graph graphA;
    Graph graphB;
    bool hasGraphB;

    LevelData();
    void reset();
    bool isRouteLevel() const;
};

#endif
