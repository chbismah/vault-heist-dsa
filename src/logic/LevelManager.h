#ifndef LEVELMANAGER_H
#define LEVELMANAGER_H

#include "LevelData.h"
#include "JsonReader.h"
#include <string>

using namespace std;

class LevelManager
{
public:
    static const int LEVEL_COUNT = 10;
    static const int ACT_COUNT = 5;

private:
    LevelData levels[LEVEL_COUNT];
    int loadedCount;
    string lastError;

    bool loadFile(const string& path, LevelData& level);
    void applyLine(const string& key, const string& value, LevelData& level, Graph& extra, bool& hasExtra);
    string trim(const string& text);
    bool readInt(const string& text, int& value);
    string toUpper(const string& text);
    string buildValue(const string& lineKey, const string values[]);
    bool readItemObject(JsonReader& reader, string values[]);
    bool readArray(JsonReader& reader, const string& key, LevelData& level, Graph& extra, bool& hasExtra);
    bool readTopObject(JsonReader& reader, LevelData& level, Graph& extra, bool& hasExtra, bool arraysPass);
    bool loadJsonText(const string& text, LevelData& level, Graph& extra, bool& hasExtra);

public:
    LevelManager();
    int loadAll(const string& folder);
    int getLoadedCount() const;
    string getLastError() const;
    const LevelData& getLevel(int index) const;
    bool isValidIndex(int index) const;
    string fileNameFor(int index) const;
};

#endif
