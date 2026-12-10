#include "GameController.h"

GameController::GameController()
{
    currentMission = -1;
    resultRecorded = false;
    startupMessage = "";
}

bool GameController::initialize(const string& levelFolder, const string& progressFile, const string& settingsFile)
{
    save.setPaths(progressFile, settingsFile);
    save.loadSettings();
    save.loadProgress();
    int count = levels.loadAll(levelFolder);
    if (count < LevelManager::LEVEL_COUNT)
    {
        startupMessage = "Only " + to_string(count) + " of 10 missions loaded. " + levels.getLastError();
        return count > 0;
    }
    startupMessage = "All 10 missions loaded. " + save.getLastMessage();
    return true;
}

string GameController::getStartupMessage() const
{
    return startupMessage;
}

int GameController::getLevelCount() const
{
    return LevelManager::LEVEL_COUNT;
}

const LevelData& GameController::getLevel(int index) const
{
    return levels.getLevel(index);
}

bool GameController::isLevelLoaded(int index) const
{
    return levels.isValidIndex(index) && levels.getLevel(index).loaded;
}

bool GameController::startMission(int index)
{
    if (!isLevelLoaded(index) || !save.isUnlocked(index))
    {
        return false;
    }
    currentMission = index;
    resultRecorded = false;
    return session.begin(levels.getLevel(index));
}

void GameController::restartMission()
{
    if (currentMission >= 0)
    {
        resultRecorded = false;
        session.restart();
    }
}

int GameController::getCurrentMission() const
{
    return currentMission;
}

int GameController::getNextMission() const
{
    if (currentMission + 1 < LevelManager::LEVEL_COUNT)
    {
        return currentMission + 1;
    }
    return -1;
}

MissionSession& GameController::getSession()
{
    return session;
}

const MissionSession& GameController::getSession() const
{
    return session;
}

bool GameController::recordResultIfFinished()
{
    if (resultRecorded || currentMission < 0 || !session.isFinished())
    {
        return false;
    }
    resultRecorded = true;
    bool success = session.getStars() > 0;
    save.recordResult(currentMission, session.getStars(), session.getScore().getHeat(), success);
    return true;
}

bool GameController::campaignComplete() const
{
    return save.clearedCount() == LevelManager::LEVEL_COUNT;
}

SaveManager& GameController::getSave()
{
    return save;
}

bool GameController::isUnlocked(int index) const
{
    return save.isUnlocked(index);
}

int GameController::getStars(int index) const
{
    return save.getStars(index);
}

int GameController::totalStars() const
{
    return save.totalStars();
}

int GameController::clearedCount() const
{
    return save.clearedCount();
}

bool GameController::isActUnlocked(int act) const
{
    return save.isUnlocked((act - 1) * 2);
}

int GameController::actStars(int act) const
{
    int first = (act - 1) * 2;
    return save.getStars(first) + save.getStars(first + 1);
}

void GameController::resetProgress()
{
    save.resetProgress();
    save.saveProgress();
}

void GameController::saveSettings()
{
    save.saveSettings();
}
