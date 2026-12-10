#ifndef TESTRUNNER_H
#define TESTRUNNER_H

#include <string>

using namespace std;

class TestRunner
{
public:
    static const int MAX_TESTS = 400;

private:
    string groups[MAX_TESTS];
    string names[MAX_TESTS];
    string inputs[MAX_TESTS];
    string expected[MAX_TESTS];
    string actual[MAX_TESTS];
    bool passed[MAX_TESTS];
    int count;
    string currentGroup;

public:
    TestRunner();
    void setGroup(const string& group);
    void check(const string& name, const string& input, const string& expectedText, const string& actualText, bool ok);
    void checkInt(const string& name, const string& input, int expectedValue, int actualValue);
    void checkBool(const string& name, const string& input, bool expectedValue, bool actualValue);
    int getCount() const;
    int getPassed() const;
    void printSummary() const;
    bool writeReport(const string& path) const;
};

#endif
