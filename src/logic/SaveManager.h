#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H

#include <string>

using namespace std;

class SaveManager
{
public:
    static const int LEVEL_COUNT = 10;

private:
    string progressPath;
    string settingsPath;
    int stars[LEVEL_COUNT];
    int bestHeat[LEVEL_COUNT];
    bool cleared[LEVEL_COUNT];
    int attempts[LEVEL_COUNT];
    int musicVolume;
    int soundVolume;
    bool muted;
    bool fullscreen;
    bool introSeen;
    bool finaleSeen;
    string lastMessage;

    int clampVolume(int value) const;

public:
    SaveManager();
    void setPaths(const string& progressFile, const string& settingsFile);
    bool loadProgress();
    bool saveProgress();
    bool loadSettings();
    bool saveSettings();
    void resetProgress();

    void recordResult(int level, int earnedStars, int heat, bool success);
    bool isUnlocked(int level) const;
    bool isCleared(int level) const;
    int getStars(int level) const;
    int getBestHeat(int level) const;
    int getAttempts(int level) const;
    int totalStars() const;
    int clearedCount() const;
    int firstUnfinished() const;

    int getMusicVolume() const;
    int getSoundVolume() const;
    bool isMuted() const;
    bool isFullscreen() const;
    bool wasIntroSeen() const;
    bool wasFinaleSeen() const;
    void setMusicVolume(int value);
    void setSoundVolume(int value);
    void setMuted(bool value);
    void setFullscreen(bool value);
    void setIntroSeen(bool value);
    void setFinaleSeen(bool value);
    string getLastMessage() const;
};

#endif
