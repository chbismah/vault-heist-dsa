#ifndef CAMPAIGNTESTS_H
#define CAMPAIGNTESTS_H

#include "TestRunner.h"
#include "../src/logic/LevelManager.h"
#include "../src/logic/MissionSession.h"

class CampaignTests
{
private:
    TestRunner& runner;
    LevelManager levels;
    string levelFolder;

    bool answerCorrect(MissionSession& session);
    bool answerWrong(MissionSession& session);
    int playToEnd(MissionSession& session, int mistakesWanted);
    string levelName(int index);

    void testLoading();
    void testPerfectRuns();
    void testOneMistake();
    void testExhaustion();
    void testRunAssisted();
    void testRestart();
    void testRoutes();
    void testTieChoices();
    void testInvalidInteractions();
    void testSaveAndProgress();

public:
    CampaignTests(TestRunner& testRunner, const string& folder);
    void runAll();
};

#endif
