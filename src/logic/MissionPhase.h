#ifndef MISSIONPHASE_H
#define MISSIONPHASE_H

#include "StepList.h"
#include "AlgoResult.h"
#include "IntList.h"
#include <string>

using namespace std;

class MissionPhase
{
public:
    string title;
    string intro;
    string kind;
    string algorithm;
    int graphIndex;
    StepList steps;
    AlgoResult result;
    IntList preferred;

    MissionPhase();
    void reset();
};

#endif
