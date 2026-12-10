#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "../logic/LevelManager.h"
#include "../logic/SaveManager.h"
#include "../logic/MissionSession.h"
#include <string>

using namespace std;

class GameController
{
private:
    LevelManager levels;
    SaveManager save;
    MissionSession session;
    int currentMission;
    bool resultRecorded;
    string startupMessage;

public:
    GameController();
    bool initialize(const string& levelFolder, const string& progressFile, const string& settingsFile);
    string getStartupMessage() const;

    int getLevelCount() const;
    const LevelData& getLevel(int index) const;
    bool isLevelLoaded(int index) const;
    bool startMission(int index);
    void restartMission();
    int getCurrentMission() const;
    int getNextMission() const;
    MissionSession& getSession();
    const MissionSession& getSession() const;
    bool recordResultIfFinished();
    bool campaignComplete() const;

    SaveManager& getSave();
    bool isUnlocked(int index) const;
    int getStars(int index) const;
    int totalStars() const;
    int clearedCount() const;
    bool isActUnlocked(int act) const;
    int actStars(int act) const;
    void resetProgress();
    void saveSettings();
};

#endif
