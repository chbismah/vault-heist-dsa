#ifndef MISSIONSESSION_H
#define MISSIONSESSION_H

#include "LevelData.h"
#include "MissionPhase.h"
#include "ScoreManager.h"
#include "Validator.h"
#include "ValidationReport.h"
#include "TraversalAlgorithms.h"
#include "PathAlgorithms.h"
#include "SpanningTreeAlgorithms.h"
#include "OrderAlgorithms.h"
#include "CutAlgorithms.h"
#include "FlowAlgorithms.h"
#include <string>

using namespace std;

class MissionSession
{
public:
    static const int MAX_PHASES = 6;
    static const int MAX_ROUTE = 64;
    static const int MAX_EVENTS = 12;

private:
    const LevelData* level;
    Graph emptyGraph;
    MissionPhase phases[MAX_PHASES];
    int phaseCount;
    int phaseIndex;
    int stepIndex;
    int answeredStep;

    ScoreManager score;
    Validator validator;
    ValidationReport report;
    TraversalAlgorithms traversal;
    PathAlgorithms paths;
    SpanningTreeAlgorithms trees;
    OrderAlgorithms orders;
    CutAlgorithms cuts;
    FlowAlgorithms flows;

    AlgoStep routeStep;
    int route[MAX_ROUTE];
    int routeLength;
    int playerVertex;
    int optimalRoute[Graph::MAX_V];
    int optimalLength;

    bool selectedVertex[Graph::MAX_V];
    bool selectedEdge[Graph::MAX_E];

    string feedback;
    string feedbackKind;
    string events[MAX_EVENTS];
    int eventCount;

    bool started;
    bool finished;
    bool failed;
    int stars;
    string referenceAnswer;
    int decisionsTotal;
    int decisionsCorrect;

    void pushEvent(const string& name);
    MissionPhase& addPhase(const string& title, const string& intro, const string& kind, int graphIndex);
    AlgoStep neutralStep(const Graph& graph);
    void addDecisionCopy(MissionPhase& phase, const AlgoStep& base, const string& decision, const string& prompt,
                         const string& hint, const string& explanation);
    void addInfoCopy(MissionPhase& phase, const AlgoStep& base, const string& action, const string& message);
    string vertexList(const Graph& graph, const bool* marks);
    string edgeList(const Graph& graph, const bool* marks);
    string orderList(const Graph& graph, const int* order, int count);

    void buildMapCity();
    void buildScout();
    void buildDijkstra();
    void buildBellmanFord();
    void buildKruskal();
    void buildPrim();
    void buildKahn();
    void buildBipartite();
    void buildCuts();
    void buildFlow();
    void rebuildPhase(int index);
    void countDecisions();

    void enterPhase();
    void setupRoute();
    void refreshRouteStep();
    void handleCorrect(int choiceValue);
    void handleWrong(const string& detail);
    void finishMission();
    void runValidation();
    void failMission(const string& reason);
    void eventForStep();

public:
    MissionSession();
    bool begin(const LevelData& levelData);
    void restart();

    bool advance();
    bool autoStep();
    void autoAnswer();
    void answerVertex(int v);
    void answerEdge(int e);
    void answerOption(int option);
    void confirmSelection();
    void clearSelection();

    bool isStarted() const;
    bool isFinished() const;
    bool isFailed() const;
    bool isWaiting() const;
    bool isRoutePhase() const;
    bool isAtLastStep() const;
    const AlgoStep* currentStep() const;
    const Graph& currentGraph() const;
    const LevelData* getLevel() const;
    string currentDecision() const;
    int getPhaseIndex() const;
    int getPhaseCount() const;
    string getPhaseTitle(int index) const;
    string getPhaseIntro() const;
    int getStepIndex() const;
    int getStepCount() const;
    bool isVertexSelected(int v) const;
    bool isEdgeSelected(int e) const;
    int getPlayerVertex() const;
    int getRouteLength() const;
    int getRouteVertex(int index) const;
    string getFeedback() const;
    string getFeedbackKind() const;
    string popEvent();
    const ScoreManager& getScore() const;
    const ValidationReport& getReport() const;
    int getStars() const;
    string getReferenceAnswer() const;
    int getDecisionsTotal() const;
    int getDecisionsCorrect() const;
};

#endif
