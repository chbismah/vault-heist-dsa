#include "ScoreManager.h"
#include <cmath>

ScoreManager::ScoreManager()
{
    startSelectionLevel(4);
}

void ScoreManager::startRouteLevel(int referenceOptimalCost, int budget)
{
    routeLevel = true;
    heat = 0;
    mistakes = 0;
    mistakeBudget = budget;
    referenceCost = referenceOptimalCost;
    routeCost = 0;
    assisted = false;
    capacity = (int)ceil(1.5 * referenceOptimalCost) + 2;
    penalty = ROUTE_MISTAKE_HEAT;
}

void ScoreManager::startSelectionLevel(int budget)
{
    routeLevel = false;
    heat = 0;
    mistakes = 0;
    if (budget < 1)
    {
        budget = 1;
    }
    mistakeBudget = budget;
    referenceCost = 0;
    routeCost = 0;
    assisted = false;
    capacity = SELECTION_CAPACITY;
    penalty = (SELECTION_CAPACITY + budget - 1) / budget;
}

void ScoreManager::addMistake()
{
    mistakes++;
    heat += penalty;
}

void ScoreManager::addTravel(int cost)
{
    if (cost > 0)
    {
        heat += cost;
    }
    routeCost += cost;
}

void ScoreManager::setRouteCost(int cost)
{
    routeCost = cost;
}

void ScoreManager::markAssisted()
{
    assisted = true;
}

bool ScoreManager::isExhausted() const
{
    if (routeLevel)
    {
        return heat > capacity || mistakes >= mistakeBudget;
    }
    return heat >= capacity;
}

int ScoreManager::computeStars(bool validResult) const
{
    if (!validResult || isExhausted())
    {
        return 0;
    }
    if (assisted)
    {
        return 1;
    }
    if (routeLevel)
    {
        if (routeCost == referenceCost && mistakes == 0)
        {
            return 3;
        }
        if (routeCost * 4 <= referenceCost * 5 && mistakes <= 1)
        {
            return 2;
        }
        return 1;
    }
    if (mistakes == 0)
    {
        return 3;
    }
    if (mistakes == 1)
    {
        return 2;
    }
    return 1;
}

string ScoreManager::starReason(bool validResult) const
{
    if (!validResult)
    {
        return "The result failed validation.";
    }
    if (isExhausted())
    {
        return "The heat budget was exhausted - the Warden caught you.";
    }
    if (assisted)
    {
        return "Run solved at least one decision for you, so the score is capped at 1 star.";
    }
    if (routeLevel)
    {
        if (routeCost == referenceCost && mistakes == 0)
        {
            return "Optimal route with no mistakes.";
        }
        if (routeCost * 4 <= referenceCost * 5 && mistakes <= 1)
        {
            return "Route within 1.25 x the optimal cost with at most one mistake.";
        }
        return "Escaped before the heat ran out.";
    }
    if (mistakes == 0)
    {
        return "Every decision was correct.";
    }
    if (mistakes == 1)
    {
        return "Only one wrong decision.";
    }
    return "Completed before the alarm budget ran out.";
}

bool ScoreManager::isRouteLevel() const
{
    return routeLevel;
}

int ScoreManager::getHeat() const
{
    return heat;
}

int ScoreManager::getCapacity() const
{
    return capacity;
}

int ScoreManager::getMistakes() const
{
    return mistakes;
}

int ScoreManager::getMistakeBudget() const
{
    return mistakeBudget;
}

int ScoreManager::getReferenceCost() const
{
    return referenceCost;
}

int ScoreManager::getRouteCost() const
{
    return routeCost;
}

bool ScoreManager::wasAssisted() const
{
    return assisted;
}

float ScoreManager::heatRatio() const
{
    if (capacity <= 0)
    {
        return 0.0f;
    }
    float ratio = (float)heat / (float)capacity;
    if (ratio > 1.0f)
    {
        ratio = 1.0f;
    }
    return ratio;
}
