#include "LevelData.h"

LevelData::LevelData()
{
    reset();
}

void LevelData::reset()
{
    id = "";
    act = 0;
    actName = "";
    title = "";
    type = "";
    conceptName = "";
    story = "";
    objective = "";
    background = "";
    complexity = "";
    explanation = "";
    dialogueCount = 0;
    showWeights = true;
    showCapacity = false;
    source = 0;
    target = -1;
    mistakeBudget = 4;
    focusVertex = 0;
    pairA = 0;
    pairB = 1;
    expectCost = 0;
    expectCount = 0;
    expectFlow = 0;
    expectTree = 0;
    expectCycleA = false;
    expectCycleB = false;
    loaded = false;
    loadError = "";
    hasGraphB = false;
    graphA.clear();
    graphB.clear();
}

bool LevelData::isRouteLevel() const
{
    return type == "DIJKSTRA";
}
