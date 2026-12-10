#ifndef SCOREMANAGER_H
#define SCOREMANAGER_H

#include <string>

using namespace std;

class ScoreManager
{
public:
    static const int SELECTION_CAPACITY = 100;
    static const int ROUTE_MISTAKE_HEAT = 2;

private:
    bool routeLevel;
    int heat;
    int capacity;
    int mistakes;
    int mistakeBudget;
    int penalty;
    int referenceCost;
    int routeCost;
    bool assisted;

public:
    ScoreManager();
    void startRouteLevel(int referenceOptimalCost, int budget);
    void startSelectionLevel(int budget);
    void addMistake();
    void addTravel(int cost);
    void setRouteCost(int cost);
    void markAssisted();
    bool isExhausted() const;
    int computeStars(bool validResult) const;
    string starReason(bool validResult) const;

    bool isRouteLevel() const;
    int getHeat() const;
    int getCapacity() const;
    int getMistakes() const;
    int getMistakeBudget() const;
    int getReferenceCost() const;
    int getRouteCost() const;
    bool wasAssisted() const;
    float heatRatio() const;
};

#endif
