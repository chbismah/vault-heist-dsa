#include "MissionPhase.h"

MissionPhase::MissionPhase()
{
    reset();
}

void MissionPhase::reset()
{
    title = "";
    intro = "";
    kind = "STEPS";
    algorithm = "";
    graphIndex = 0;
    steps.clear();
    result.reset();
    preferred.clear();
}
