#ifndef JSONREADER_H
#define JSONREADER_H

#include <string>

using namespace std;

class JsonReader
{
private:
    string text;
    int position;
    bool failed;

public:
    JsonReader();
    void setText(const string& newText);
    void skipSpaces();
    char peek();
    bool accept(char expected);
    bool expect(char expected);
    bool readString(string& result);
    bool readNumber(string& result);
    bool readValueAsText(string& result);
    bool skipValue();
    bool hasFailed() const;
    bool atEnd();
};

#endif
