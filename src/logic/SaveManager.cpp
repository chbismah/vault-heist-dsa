#include "SaveManager.h"
#include <fstream>
#include <sstream>

SaveManager::SaveManager()
{
    progressPath = "savegame.txt";
    settingsPath = "settings.txt";
    musicVolume = 60;
    soundVolume = 80;
    muted = false;
    fullscreen = false;
    introSeen = false;
    finaleSeen = false;
    lastMessage = "";
    resetProgress();
}

void SaveManager::setPaths(const string& progressFile, const string& settingsFile)
{
    progressPath = progressFile;
    settingsPath = settingsFile;
}

int SaveManager::clampVolume(int value) const
{
    if (value < 0)
    {
        return 0;
    }
    if (value > 100)
    {
        return 100;
    }
    return value;
}

void SaveManager::resetProgress()
{
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        stars[i] = 0;
        bestHeat[i] = -1;
        cleared[i] = false;
        attempts[i] = 0;
    }
    finaleSeen = false;
}

bool SaveManager::loadProgress()
{
    ifstream file(progressPath.c_str());
    if (!file.is_open())
    {
        lastMessage = "No save file yet - starting a new campaign.";
        return false;
    }
    resetProgress();
    string line;
    int good = 0;
    while (getline(file, line))
    {
        stringstream reader(line);
        string key;
        reader >> key;
        if (key == "LEVEL")
        {
            int index = -1;
            int savedStars = 0;
            int heat = -1;
            int done = 0;
            int tries = 0;
            reader >> index >> savedStars >> heat >> done >> tries;
            if (!reader.fail() && index >= 0 && index < LEVEL_COUNT && savedStars >= 0 && savedStars <= 3)
            {
                stars[index] = savedStars;
                bestHeat[index] = heat;
                cleared[index] = done == 1;
                attempts[index] = tries;
                good++;
            }
        }
        else if (key == "FINALE")
        {
            int seen = 0;
            reader >> seen;
            finaleSeen = seen == 1;
        }
    }
    file.close();
    lastMessage = "Loaded progress for " + to_string(good) + " missions.";
    return true;
}

bool SaveManager::saveProgress()
{
    ofstream file(progressPath.c_str());
    if (!file.is_open())
    {
        lastMessage = "Could not write " + progressPath;
        return false;
    }
    file << "# Vault Heist save file: LEVEL index stars bestHeat cleared attempts" << endl;
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        file << "LEVEL " << i << " " << stars[i] << " " << bestHeat[i] << " " << (cleared[i] ? 1 : 0) << " "
             << attempts[i] << endl;
    }
    file << "FINALE " << (finaleSeen ? 1 : 0) << endl;
    file.close();
    return true;
}

bool SaveManager::loadSettings()
{
    ifstream file(settingsPath.c_str());
    if (!file.is_open())
    {
        return false;
    }
    string key;
    int value = 0;
    while (file >> key >> value)
    {
        if (key == "MUSIC")
        {
            musicVolume = clampVolume(value);
        }
        else if (key == "SOUND")
        {
            soundVolume = clampVolume(value);
        }
        else if (key == "MUTED")
        {
            muted = value == 1;
        }
        else if (key == "FULLSCREEN")
        {
            fullscreen = value == 1;
        }
        else if (key == "INTRO_SEEN")
        {
            introSeen = value == 1;
        }
    }
    file.close();
    return true;
}

bool SaveManager::saveSettings()
{
    ofstream file(settingsPath.c_str());
    if (!file.is_open())
    {
        lastMessage = "Could not write " + settingsPath;
        return false;
    }
    file << "MUSIC " << musicVolume << endl;
    file << "SOUND " << soundVolume << endl;
    file << "MUTED " << (muted ? 1 : 0) << endl;
    file << "FULLSCREEN " << (fullscreen ? 1 : 0) << endl;
    file << "INTRO_SEEN " << (introSeen ? 1 : 0) << endl;
    file.close();
    return true;
}

void SaveManager::recordResult(int level, int earnedStars, int heat, bool success)
{
    if (level < 0 || level >= LEVEL_COUNT)
    {
        return;
    }
    attempts[level]++;
    if (success && earnedStars > 0)
    {
        cleared[level] = true;
        if (earnedStars > stars[level])
        {
            stars[level] = earnedStars;
        }
        if (bestHeat[level] == -1 || heat < bestHeat[level])
        {
            bestHeat[level] = heat;
        }
    }
    saveProgress();
}

bool SaveManager::isUnlocked(int level) const
{
    if (level <= 0)
    {
        return true;
    }
    if (level >= LEVEL_COUNT)
    {
        return false;
    }
    return cleared[level - 1];
}

bool SaveManager::isCleared(int level) const
{
    if (level < 0 || level >= LEVEL_COUNT)
    {
        return false;
    }
    return cleared[level];
}

int SaveManager::getStars(int level) const
{
    if (level < 0 || level >= LEVEL_COUNT)
    {
        return 0;
    }
    return stars[level];
}

int SaveManager::getBestHeat(int level) const
{
    if (level < 0 || level >= LEVEL_COUNT)
    {
        return -1;
    }
    return bestHeat[level];
}

int SaveManager::getAttempts(int level) const
{
    if (level < 0 || level >= LEVEL_COUNT)
    {
        return 0;
    }
    return attempts[level];
}

int SaveManager::totalStars() const
{
    int total = 0;
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        total += stars[i];
    }
    return total;
}

int SaveManager::clearedCount() const
{
    int total = 0;
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        if (cleared[i])
        {
            total++;
        }
    }
    return total;
}

int SaveManager::firstUnfinished() const
{
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        if (!cleared[i])
        {
            return i;
        }
    }
    return LEVEL_COUNT - 1;
}

int SaveManager::getMusicVolume() const
{
    return musicVolume;
}

int SaveManager::getSoundVolume() const
{
    return soundVolume;
}

bool SaveManager::isMuted() const
{
    return muted;
}

bool SaveManager::isFullscreen() const
{
    return fullscreen;
}

bool SaveManager::wasIntroSeen() const
{
    return introSeen;
}

bool SaveManager::wasFinaleSeen() const
{
    return finaleSeen;
}

void SaveManager::setMusicVolume(int value)
{
    musicVolume = clampVolume(value);
}

void SaveManager::setSoundVolume(int value)
{
    soundVolume = clampVolume(value);
}

void SaveManager::setMuted(bool value)
{
    muted = value;
}

void SaveManager::setFullscreen(bool value)
{
    fullscreen = value;
}

void SaveManager::setIntroSeen(bool value)
{
    introSeen = value;
}

void SaveManager::setFinaleSeen(bool value)
{
    finaleSeen = value;
}

string SaveManager::getLastMessage() const
{
    return lastMessage;
}
