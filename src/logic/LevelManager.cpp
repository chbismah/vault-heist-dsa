#include "LevelManager.h"
#include <fstream>
#include <sstream>

LevelManager::LevelManager()
{
    loadedCount = 0;
    lastError = "";
}

string LevelManager::trim(const string& text)
{
    int start = 0;
    int end = (int)text.size() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r'))
    {
        start++;
    }
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r'))
    {
        end--;
    }
    if (end < start)
    {
        return "";
    }
    return text.substr(start, end - start + 1);
}

bool LevelManager::readInt(const string& text, int& value)
{
    stringstream reader(text);
    reader >> value;
    return !reader.fail();
}

string LevelManager::fileNameFor(int index) const
{
    int act = index / 2 + 1;
    int part = index % 2 + 1;
    return "level_" + to_string(act) + "_" + to_string(part) + ".json";
}

void LevelManager::applyLine(const string& key, const string& value, LevelData& level, Graph& extra, bool& hasExtra)
{
    int number = 0;
    if (key == "ID")
    {
        level.id = value;
    }
    else if (key == "ACT")
    {
        readInt(value, level.act);
    }
    else if (key == "ACTNAME")
    {
        level.actName = value;
    }
    else if (key == "TITLE")
    {
        level.title = value;
    }
    else if (key == "TYPE")
    {
        level.type = value;
    }
    else if (key == "CONCEPT")
    {
        level.conceptName = value;
    }
    else if (key == "STORY")
    {
        if (level.story != "")
        {
            level.story += " ";
        }
        level.story += value;
    }
    else if (key == "OBJECTIVE")
    {
        level.objective = value;
    }
    else if (key == "BACKGROUND")
    {
        level.background = value;
    }
    else if (key == "COMPLEXITY")
    {
        level.complexity = value;
    }
    else if (key == "EXPLAIN")
    {
        if (level.explanation != "")
        {
            level.explanation += " ";
        }
        level.explanation += value;
    }
    else if (key == "LINE")
    {
        int colon = (int)value.find(':');
        if (colon > 0 && level.dialogueCount < LevelData::MAX_LINES)
        {
            level.dialogueSpeaker[level.dialogueCount] = trim(value.substr(0, colon));
            level.dialogueText[level.dialogueCount] = trim(value.substr(colon + 1));
            level.dialogueCount++;
        }
    }
    else if (key == "DIRECTED")
    {
        readInt(value, number);
        level.graphA.setDirected(number == 1);
        extra.setDirected(number == 1);
    }
    else if (key == "SHOWWEIGHTS")
    {
        readInt(value, number);
        level.showWeights = number == 1;
    }
    else if (key == "SHOWCAPACITY")
    {
        readInt(value, number);
        level.showCapacity = number == 1;
    }
    else if (key == "SOURCE")
    {
        readInt(value, level.source);
    }
    else if (key == "TARGET")
    {
        readInt(value, level.target);
    }
    else if (key == "MISTAKES")
    {
        readInt(value, level.mistakeBudget);
    }
    else if (key == "FOCUS")
    {
        readInt(value, level.focusVertex);
    }
    else if (key == "PAIR")
    {
        stringstream reader(value);
        reader >> level.pairA >> level.pairB;
    }
    else if (key == "EXPECT_COST")
    {
        readInt(value, level.expectCost);
    }
    else if (key == "EXPECT_COUNT")
    {
        readInt(value, level.expectCount);
    }
    else if (key == "EXPECT_FLOW")
    {
        readInt(value, level.expectFlow);
    }
    else if (key == "EXPECT_TREE")
    {
        readInt(value, level.expectTree);
    }
    else if (key == "EXPECT_CYCLE_A")
    {
        readInt(value, number);
        level.expectCycleA = number == 1;
    }
    else if (key == "EXPECT_CYCLE_B")
    {
        readInt(value, number);
        level.expectCycleB = number == 1;
    }
    else if (key == "VERTEX")
    {
        stringstream reader(value);
        int id = 0;
        int x = 0;
        int y = 0;
        reader >> id >> x >> y;
        string label;
        getline(reader, label);
        label = trim(label);
        if (reader.fail() && label == "")
        {
            lastError = "Bad VERTEX line in level " + level.id;
            return;
        }
        int made = level.graphA.addVertex(label, x, y);
        extra.addVertex(label, x, y);
        if (made != id)
        {
            lastError = "Vertex ids must be 0,1,2... in order (level " + level.id + ")";
        }
    }
    else if (key == "EDGE" || key == "EXTRA")
    {
        stringstream reader(value);
        int from = -1;
        int to = -1;
        int weight = 0;
        int capacity = 0;
        reader >> from >> to >> weight >> capacity;
        if (reader.fail())
        {
            stringstream retry(value);
            retry >> from >> to >> weight;
            capacity = 0;
        }
        if (key == "EDGE")
        {
            if (level.graphA.addEdge(from, to, weight, capacity) == -1)
            {
                lastError = "Bad EDGE line in level " + level.id;
            }
            extra.addEdge(from, to, weight, capacity);
        }
        else
        {
            hasExtra = true;
            if (extra.addEdge(from, to, weight, capacity) == -1)
            {
                lastError = "Bad EXTRA line in level " + level.id;
            }
        }
    }
}

string LevelManager::toUpper(const string& text)
{
    string result = text;
    for (int i = 0; i < (int)result.size(); i++)
    {
        if (result[i] >= 'a' && result[i] <= 'z')
        {
            result[i] = (char)(result[i] - 32);
        }
    }
    return result;
}

string LevelManager::buildValue(const string& lineKey, const string values[])
{
    if (lineKey == "VERTEX")
    {
        return values[0] + " " + values[1] + " " + values[2] + " " + values[3];
    }
    if (lineKey == "LINE")
    {
        return values[8] + ": " + values[9];
    }
    string capacity = values[7];
    if (capacity == "")
    {
        capacity = "0";
    }
    return values[4] + " " + values[5] + " " + values[6] + " " + capacity;
}

bool LevelManager::readItemObject(JsonReader& reader, string values[])
{
    string names[10] = {"id", "x", "y", "label", "from", "to", "weight", "capacity", "speaker", "text"};
    for (int i = 0; i < 10; i++)
    {
        values[i] = "";
    }
    if (!reader.expect('{'))
    {
        return false;
    }
    if (reader.accept('}'))
    {
        return true;
    }
    while (true)
    {
        string key;
        string value;
        if (!reader.readString(key) || !reader.expect(':'))
        {
            return false;
        }
        if (reader.peek() == '[' || reader.peek() == '{')
        {
            if (!reader.skipValue())
            {
                return false;
            }
        }
        else
        {
            if (!reader.readValueAsText(value))
            {
                return false;
            }
            for (int i = 0; i < 10; i++)
            {
                if (names[i] == key)
                {
                    values[i] = value;
                }
            }
        }
        if (reader.accept(','))
        {
            continue;
        }
        break;
    }
    return reader.expect('}');
}

bool LevelManager::readArray(JsonReader& reader, const string& key, LevelData& level, Graph& extra, bool& hasExtra)
{
    string lineKey = "";
    if (key == "vertices")
    {
        lineKey = "VERTEX";
    }
    else if (key == "edges")
    {
        lineKey = "EDGE";
    }
    else if (key == "extra")
    {
        lineKey = "EXTRA";
    }
    else if (key == "lines")
    {
        lineKey = "LINE";
    }
    else if (key == "pair")
    {
        lineKey = "PAIR";
    }
    if (lineKey == "")
    {
        return reader.skipValue();
    }
    if (!reader.expect('['))
    {
        return false;
    }
    if (reader.accept(']'))
    {
        return true;
    }
    string pairText = "";
    while (true)
    {
        if (lineKey == "PAIR")
        {
            string number;
            if (!reader.readNumber(number))
            {
                return false;
            }
            if (pairText != "")
            {
                pairText += " ";
            }
            pairText += number;
        }
        else
        {
            string values[10];
            if (!readItemObject(reader, values))
            {
                return false;
            }
            applyLine(lineKey, buildValue(lineKey, values), level, extra, hasExtra);
        }
        if (reader.accept(','))
        {
            continue;
        }
        break;
    }
    if (!reader.expect(']'))
    {
        return false;
    }
    if (lineKey == "PAIR")
    {
        applyLine("PAIR", pairText, level, extra, hasExtra);
    }
    return true;
}

bool LevelManager::readTopObject(JsonReader& reader, LevelData& level, Graph& extra, bool& hasExtra, bool arraysPass)
{
    if (!reader.expect('{'))
    {
        return false;
    }
    if (reader.accept('}'))
    {
        return true;
    }
    while (true)
    {
        string key;
        string value;
        if (!reader.readString(key) || !reader.expect(':'))
        {
            return false;
        }
        char next = reader.peek();
        if (next == '[' && arraysPass)
        {
            if (!readArray(reader, key, level, extra, hasExtra))
            {
                return false;
            }
        }
        else if (next == '[' || next == '{' || arraysPass)
        {
            if (!reader.skipValue())
            {
                return false;
            }
        }
        else
        {
            if (!reader.readValueAsText(value))
            {
                return false;
            }
            applyLine(toUpper(key), value, level, extra, hasExtra);
        }
        if (reader.accept(','))
        {
            continue;
        }
        break;
    }
    return reader.expect('}');
}

bool LevelManager::loadJsonText(const string& text, LevelData& level, Graph& extra, bool& hasExtra)
{
    JsonReader reader;
    reader.setText(text);
    if (!readTopObject(reader, level, extra, hasExtra, false))
    {
        return false;
    }
    reader.setText(text);
    return readTopObject(reader, level, extra, hasExtra, true);
}

bool LevelManager::loadFile(const string& path, LevelData& level)
{
    level.reset();
    ifstream file(path.c_str());
    if (!file.is_open())
    {
        level.loadError = "Cannot open " + path;
        lastError = level.loadError;
        return false;
    }
    Graph extra;
    bool hasExtra = false;
    stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    if (!loadJsonText(buffer.str(), level, extra, hasExtra))
    {
        level.loadError = "Level file " + path + " is not valid JSON";
        lastError = level.loadError;
        return false;
    }
    if (level.graphA.getVertexCount() == 0 || level.type == "")
    {
        level.loadError = "Level file " + path + " has no graph or no TYPE";
        lastError = level.loadError;
        return false;
    }
    if (!level.graphA.validVertex(level.source))
    {
        level.loadError = "Level " + level.id + " has an invalid SOURCE";
        lastError = level.loadError;
        return false;
    }
    if (hasExtra)
    {
        level.graphB.copyFrom(extra);
        level.hasGraphB = true;
    }
    level.loaded = true;
    return true;
}

int LevelManager::loadAll(const string& folder)
{
    loadedCount = 0;
    lastError = "";
    for (int i = 0; i < LEVEL_COUNT; i++)
    {
        string path = folder + "/" + fileNameFor(i);
        if (loadFile(path, levels[i]))
        {
            loadedCount++;
        }
    }
    return loadedCount;
}

int LevelManager::getLoadedCount() const
{
    return loadedCount;
}

string LevelManager::getLastError() const
{
    return lastError;
}

const LevelData& LevelManager::getLevel(int index) const
{
    if (index < 0 || index >= LEVEL_COUNT)
    {
        return levels[0];
    }
    return levels[index];
}

bool LevelManager::isValidIndex(int index) const
{
    return index >= 0 && index < LEVEL_COUNT;
}
