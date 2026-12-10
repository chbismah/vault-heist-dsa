#include "CampaignTests.h"
#include "../src/logic/PathAlgorithms.h"
#include "../src/logic/SaveManager.h"
#include "../src/controller/GameController.h"
#include <cstdio>

CampaignTests::CampaignTests(TestRunner& testRunner, const string& folder) : runner(testRunner)
{
    levelFolder = folder;
}

string CampaignTests::levelName(int index)
{
    const LevelData& level = levels.getLevel(index);
    return level.id + " " + level.title;
}

bool CampaignTests::answerCorrect(MissionSession& session)
{
    string decision = session.currentDecision();
    const AlgoStep* step = session.currentStep();
    const Graph& graph = session.currentGraph();
    if (decision == "PICK_VERTEX")
    {
        for (int v = 0; v < graph.getVertexCount(); v++)
        {
            if (step->acceptVertex[v])
            {
                session.answerVertex(v);
                return true;
            }
        }
    }
    else if (decision == "PICK_EDGE")
    {
        for (int e = 0; e < graph.getEdgeCount(); e++)
        {
            if (step->acceptEdge[e])
            {
                session.answerEdge(e);
                return true;
            }
        }
    }
    else if (decision == "CHOICE")
    {
        session.answerOption(step->correctOption);
        return true;
    }
    else if (decision == "MULTI_VERTEX")
    {
        session.clearSelection();
        for (int v = 0; v < graph.getVertexCount(); v++)
        {
            if (step->acceptVertex[v])
            {
                session.answerVertex(v);
            }
        }
        session.confirmSelection();
        return true;
    }
    else if (decision == "MULTI_EDGE")
    {
        session.clearSelection();
        for (int e = 0; e < graph.getEdgeCount(); e++)
        {
            if (step->acceptEdge[e])
            {
                session.answerEdge(e);
            }
        }
        session.confirmSelection();
        return true;
    }
    else if (decision == "ROUTE")
    {
        PathAlgorithms paths;
        AlgoResult result;
        paths.dijkstra(graph, session.getPlayerVertex(), NULL, false, result, NULL);
        int path[Graph::MAX_V];
        int length = paths.buildPath(result, session.getPlayerVertex(), session.getLevel()->target, path, Graph::MAX_V);
        if (length >= 2)
        {
            session.answerVertex(path[1]);
            return true;
        }
    }
    return false;
}

bool CampaignTests::answerWrong(MissionSession& session)
{
    string decision = session.currentDecision();
    const AlgoStep* step = session.currentStep();
    const Graph& graph = session.currentGraph();
    if (decision == "PICK_VERTEX")
    {
        for (int v = 0; v < graph.getVertexCount(); v++)
        {
            if (!step->acceptVertex[v])
            {
                session.answerVertex(v);
                return true;
            }
        }
    }
    else if (decision == "PICK_EDGE")
    {
        for (int e = 0; e < graph.getEdgeCount(); e++)
        {
            if (!step->acceptEdge[e])
            {
                session.answerEdge(e);
                return true;
            }
        }
    }
    else if (decision == "CHOICE")
    {
        session.answerOption((step->correctOption + 1) % step->optionCount);
        return true;
    }
    else if (decision == "MULTI_VERTEX" || decision == "MULTI_EDGE")
    {
        session.clearSelection();
        session.confirmSelection();
        return true;
    }
    return false;
}

int CampaignTests::playToEnd(MissionSession& session, int mistakesWanted)
{
    int mistakesMade = 0;
    int guard = 0;
    while (!session.isFinished() && guard < 5000)
    {
        guard++;
        if (session.isWaiting())
        {
            if (mistakesMade < mistakesWanted && answerWrong(session))
            {
                mistakesMade++;
            }
            else
            {
                answerCorrect(session);
            }
        }
        else if (session.isRoutePhase())
        {
            answerCorrect(session);
        }
        else
        {
            session.advance();
        }
    }
    return guard;
}

void CampaignTests::runAll()
{
    testLoading();
    testPerfectRuns();
    testOneMistake();
    testExhaustion();
    testRunAssisted();
    testRestart();
    testRoutes();
    testTieChoices();
    testInvalidInteractions();
    testSaveAndProgress();
}

void CampaignTests::testLoading()
{
    runner.setGroup("Level loading");
    int count = levels.loadAll(levelFolder);
    runner.checkInt("All ten predefined missions load", levelFolder, 10, count);
    string types[10] = {"MAP_CITY", "SCOUT", "DIJKSTRA", "BELLMAN_FORD", "KRUSKAL", "PRIM", "KAHN", "BIPARTITE", "CUTS", "FLOW"};
    for (int i = 0; i < 10; i++)
    {
        const LevelData& level = levels.getLevel(i);
        runner.check("Mission " + level.id + " type", levels.fileNameFor(i), types[i], level.type, level.type == types[i]);
    }
    LevelManager broken;
    int none = broken.loadAll("folder/that/does/not/exist");
    runner.checkInt("Missing level folder is handled (no crash)", "bad folder", 0, none);
}

void CampaignTests::testPerfectRuns()
{
    runner.setGroup("Perfect play-through of all ten missions");
    for (int i = 0; i < 10; i++)
    {
        MissionSession session;
        bool ok = session.begin(levels.getLevel(i));
        int steps = playToEnd(session, 0);
        const ValidationReport& report = session.getReport();
        string detail = to_string(report.passedCount()) + "/" + to_string(report.size()) + " checks, " +
                        to_string(session.getStars()) + " stars, " + to_string(session.getDecisionsCorrect()) + "/" +
                        to_string(session.getDecisionsTotal()) + " decisions";
        runner.check(levelName(i) + ": all correct choices", "player answers every decision correctly",
                     "validation passed, 3 stars", detail,
                     ok && steps < 5000 && session.isFinished() && report.allPassed() && report.size() > 0 &&
                     session.getStars() == 3);
    }
}

void CampaignTests::testOneMistake()
{
    runner.setGroup("One wrong choice per mission");
    for (int i = 0; i < 10; i++)
    {
        MissionSession session;
        session.begin(levels.getLevel(i));
        playToEnd(session, 1);
        int expectedStars = 2;
        runner.check(levelName(i) + ": one mistake", "first decision answered wrong, then correct",
                     "2 stars, 1 mistake", to_string(session.getStars()) + " stars, " +
                     to_string(session.getScore().getMistakes()) + " mistake(s)",
                     session.getStars() == expectedStars && session.getScore().getMistakes() == 1 &&
                     session.getReport().allPassed());
    }
}

void CampaignTests::testExhaustion()
{
    runner.setGroup("Heat / mistake budget exhausted");
    for (int i = 0; i < 10; i++)
    {
        MissionSession session;
        session.begin(levels.getLevel(i));
        int guard = 0;
        while (!session.isFinished() && guard < 2000)
        {
            guard++;
            if (session.isWaiting())
            {
                answerWrong(session);
            }
            else if (session.isRoutePhase())
            {
                answerCorrect(session);
            }
            else
            {
                session.advance();
            }
        }
        runner.check(levelName(i) + ": keep answering wrong", "every decision answered wrong",
                     "failed, 0 stars", string(session.isFailed() ? "failed" : "not failed") + ", " +
                     to_string(session.getStars()) + " stars, heat " + to_string(session.getScore().getHeat()) + "/" +
                     to_string(session.getScore().getCapacity()),
                     session.isFailed() && session.getStars() == 0);
    }
}

void CampaignTests::testRunAssisted()
{
    runner.setGroup("Run button (auto-complete)");
    for (int i = 0; i < 10; i++)
    {
        MissionSession session;
        session.begin(levels.getLevel(i));
        int guard = 0;
        while (!session.isFinished() && guard < 5000)
        {
            session.autoStep();
            guard++;
        }
        runner.check(levelName(i) + ": Run to completion", "press Run from the start",
                     "valid result, capped at 1 star", string(session.getReport().allPassed() ? "valid" : "invalid") + ", " +
                     to_string(session.getStars()) + " star(s)",
                     session.isFinished() && session.getReport().allPassed() && session.getStars() == 1);
    }
}

void CampaignTests::testRestart()
{
    runner.setGroup("Restart");
    MissionSession session;
    session.begin(levels.getLevel(1));
    playToEnd(session, 2);
    bool wasFinished = session.isFinished();
    session.restart();
    runner.check("Restart restores the initial level state", "1.2 finished with 2 mistakes, then Restart",
                 "phase 0, step 0, heat 0, not finished",
                 "phase " + to_string(session.getPhaseIndex()) + ", step " + to_string(session.getStepIndex()) + ", heat " +
                 to_string(session.getScore().getHeat()) + (session.isFinished() ? ", finished" : ", not finished"),
                 wasFinished && session.getPhaseIndex() == 0 && session.getStepIndex() == 0 &&
                 session.getScore().getHeat() == 0 && !session.isFinished());
    playToEnd(session, 0);
    runner.checkInt("Mission can be replayed for 3 stars after restart", "1.2 replay", 3, session.getStars());
}

void CampaignTests::testRoutes()
{
    runner.setGroup("Route mission (2.1) heat and stars");
    const LevelData& level = levels.getLevel(2);
    MissionSession session;
    session.begin(level);
    while (!session.isRoutePhase() && !session.isFinished())
    {
        if (session.isWaiting())
        {
            answerCorrect(session);
        }
        else
        {
            session.advance();
        }
    }
    runner.checkInt("Heat capacity = ceil(1.5 x 16) + 2", "reference cost 16", 26, session.getScore().getCapacity());
    int slower[] = {1, 3, 4, 6, 7};
    for (int i = 0; i < 5; i++)
    {
        session.answerVertex(slower[i]);
    }
    runner.check("Route within 1.25 x optimal", "Vault-Hollow Oak-Witch Well-Ruined Arch-Centaur Camp-Airfield (19)",
                 "2 stars", to_string(session.getStars()) + " stars, cost " + to_string(session.getScore().getRouteCost()),
                 session.getStars() == 2 && session.getScore().getRouteCost() == 19);

    session.restart();
    while (!session.isRoutePhase() && !session.isFinished())
    {
        if (session.isWaiting())
        {
            answerCorrect(session);
        }
        else
        {
            session.advance();
        }
    }
    int longer[] = {1, 4, 7};
    for (int i = 0; i < 3; i++)
    {
        session.answerVertex(longer[i]);
    }
    runner.check("Valid but expensive route", "Vault-Hollow Oak-Ruined Arch-Airfield (21)", "1 star",
                 to_string(session.getStars()) + " stars, cost " + to_string(session.getScore().getRouteCost()),
                 session.getStars() == 1 && session.getScore().getRouteCost() == 21);

    session.restart();
    while (!session.isRoutePhase() && !session.isFinished())
    {
        if (session.isWaiting())
        {
            answerCorrect(session);
        }
        else
        {
            session.advance();
        }
    }
    int guard = 0;
    while (!session.isFinished() && guard < 50)
    {
        session.answerVertex(1);
        session.answerVertex(0);
        guard++;
    }
    runner.check("Wandering back and forth burns the heat budget", "Vault <-> Hollow Oak repeatedly",
                 "caught, 0 stars", string(session.isFailed() ? "caught" : "free") + ", heat " +
                 to_string(session.getScore().getHeat()), session.isFailed() && session.getStars() == 0);
}

void CampaignTests::testTieChoices()
{
    runner.setGroup("Equally valid choices (ties)");
    MissionSession session;
    session.begin(levels.getLevel(6));
    while (!session.isWaiting())
    {
        session.advance();
    }
    const AlgoStep* step = session.currentStep();
    int alternative = -1;
    for (int v = 0; v < session.currentGraph().getVertexCount(); v++)
    {
        if (step->acceptVertex[v] && v != step->expected)
        {
            alternative = v;
            break;
        }
    }
    session.answerVertex(alternative);
    runner.checkInt("Choosing a different ready task is not a mistake", "4.1: pick Forge Key before Scout Tower", 0,
                    session.getScore().getMistakes());
    playToEnd(session, 0);
    runner.check("Alternative order still validates and earns 3 stars", "4.1 completed with the alternative order",
                 "valid, 3 stars", string(session.getReport().allPassed() ? "valid" : "invalid") + ", " +
                 to_string(session.getStars()) + " stars", session.getReport().allPassed() && session.getStars() == 3);
}

void CampaignTests::testInvalidInteractions()
{
    runner.setGroup("Invalid interactions");
    MissionSession session;
    session.begin(levels.getLevel(1));
    session.answerVertex(3);
    session.answerEdge(99);
    session.answerVertex(-5);
    session.answerOption(7);
    session.confirmSelection();
    runner.checkInt("Clicks while no decision is pending cost nothing", "1.2 start: random clicks", 0,
                    session.getScore().getMistakes());
    while (!session.isWaiting())
    {
        session.advance();
    }
    bool blocked = !session.advance();
    runner.checkBool("Step cannot skip a pending decision", "1.2 first BFS decision", true, blocked);

    MissionSession route;
    route.begin(levels.getLevel(2));
    while (!route.isRoutePhase())
    {
        if (route.isWaiting())
        {
            answerCorrect(route);
        }
        else
        {
            route.advance();
        }
    }
    route.answerVertex(7);
    runner.checkInt("Clicking a district with no street is ignored", "2.1: Vault -> Airfield directly", 0,
                    route.getScore().getHeat());
    LevelData empty;
    MissionSession bad;
    runner.checkBool("Unloaded level cannot start", "empty LevelData", false, bad.begin(empty));
    bad.advance();
    bad.autoStep();
    runner.checkBool("Actions on an unstarted mission are safe", "advance/autoStep", false, bad.isFinished());
}

void CampaignTests::testSaveAndProgress()
{
    runner.setGroup("Save file and campaign progression");
    remove("test_progress.txt");
    remove("test_settings.txt");
    SaveManager save;
    save.setPaths("test_progress.txt", "test_settings.txt");
    save.loadProgress();
    runner.checkBool("Mission 1 unlocked on a new campaign", "no save file", true, save.isUnlocked(0));
    runner.checkBool("Mission 2 locked on a new campaign", "no save file", false, save.isUnlocked(1));
    save.recordResult(0, 2, 30, true);
    runner.checkBool("Clearing mission 1 unlocks mission 2", "1.1 cleared with 2 stars", true, save.isUnlocked(1));
    save.recordResult(0, 1, 50, true);
    runner.checkInt("A worse replay keeps the best stars", "replay 1.1 with 1 star", 2, save.getStars(0));
    save.recordResult(1, 0, 100, false);
    runner.checkBool("A failed attempt does not clear a mission", "1.2 failed", false, save.isCleared(1));

    SaveManager reloaded;
    reloaded.setPaths("test_progress.txt", "test_settings.txt");
    reloaded.loadProgress();
    runner.check("Progress survives a restart of the game", "reload test_progress.txt", "stars 2, attempts 2, 1.2 unlocked",
                 "stars " + to_string(reloaded.getStars(0)) + ", attempts " + to_string(reloaded.getAttempts(0)) +
                 (reloaded.isUnlocked(1) ? ", 1.2 unlocked" : ", 1.2 locked"),
                 reloaded.getStars(0) == 2 && reloaded.getAttempts(0) == 2 && reloaded.isUnlocked(1));

    reloaded.setMusicVolume(150);
    reloaded.setSoundVolume(35);
    reloaded.setMuted(true);
    reloaded.saveSettings();
    SaveManager settings;
    settings.setPaths("test_progress.txt", "test_settings.txt");
    settings.loadSettings();
    runner.check("Settings saved and clamped", "music 150, sound 35, muted", "100, 35, muted",
                 to_string(settings.getMusicVolume()) + ", " + to_string(settings.getSoundVolume()) +
                 (settings.isMuted() ? ", muted" : ", sound on"),
                 settings.getMusicVolume() == 100 && settings.getSoundVolume() == 35 && settings.isMuted());

    reloaded.resetProgress();
    runner.checkBool("Reset progress locks mission 2 again", "reset", false, reloaded.isUnlocked(1));

    GameController controller;
    controller.initialize(levelFolder, "test_progress2.txt", "test_settings2.txt");
    controller.resetProgress();
    runner.checkBool("Controller refuses a locked mission", "start 5.2 on a new campaign", false, controller.startMission(9));
    bool started = controller.startMission(0);
    playToEnd(controller.getSession(), 0);
    controller.recordResultIfFinished();
    runner.check("Controller records the result and unlocks the next mission", "finish 1.1 perfectly",
                 "3 stars, 1.2 unlocked", to_string(controller.getStars(0)) + " stars" +
                 (controller.isUnlocked(1) ? ", 1.2 unlocked" : ", 1.2 locked"),
                 started && controller.getStars(0) == 3 && controller.isUnlocked(1));
    remove("test_progress.txt");
    remove("test_settings.txt");
    remove("test_progress2.txt");
    remove("test_settings2.txt");
}
