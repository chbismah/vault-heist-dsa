#include "TestRunner.h"
#include <iostream>
#include <fstream>

TestRunner::TestRunner()
{
    count = 0;
    currentGroup = "General";
}

void TestRunner::setGroup(const string& group)
{
    currentGroup = group;
    cout << endl << "== " << group << " ==" << endl;
}

void TestRunner::check(const string& name, const string& input, const string& expectedText, const string& actualText, bool ok)
{
    if (count < MAX_TESTS)
    {
        groups[count] = currentGroup;
        names[count] = name;
        inputs[count] = input;
        expected[count] = expectedText;
        actual[count] = actualText;
        passed[count] = ok;
        count++;
    }
    cout << (ok ? "  [PASS] " : "  [FAIL] ") << name << "  (expected: " << expectedText << ", actual: " << actualText << ")" << endl;
}

void TestRunner::checkInt(const string& name, const string& input, int expectedValue, int actualValue)
{
    check(name, input, to_string(expectedValue), to_string(actualValue), expectedValue == actualValue);
}

void TestRunner::checkBool(const string& name, const string& input, bool expectedValue, bool actualValue)
{
    check(name, input, expectedValue ? "true" : "false", actualValue ? "true" : "false", expectedValue == actualValue);
}

int TestRunner::getCount() const
{
    return count;
}

int TestRunner::getPassed() const
{
    int total = 0;
    for (int i = 0; i < count; i++)
    {
        if (passed[i])
        {
            total++;
        }
    }
    return total;
}

void TestRunner::printSummary() const
{
    cout << endl << "==============================" << endl;
    cout << "Tests passed: " << getPassed() << " / " << count << endl;
    cout << "==============================" << endl;
}

bool TestRunner::writeReport(const string& path) const
{
    ofstream file(path.c_str());
    if (!file.is_open())
    {
        cout << "Could not write " << path << endl;
        return false;
    }
    file << "# Vault Heist: The Escape Network - Test Report" << endl << endl;
    file << "Generated automatically by `DS_D2_Tests.exe` (tests/TestMain.cpp). Every row is a real run of the logic layer." << endl << endl;
    file << "**Result: " << getPassed() << " / " << count << " tests passed.**" << endl << endl;
    string group = "";
    for (int i = 0; i < count; i++)
    {
        if (groups[i] != group)
        {
            group = groups[i];
            file << endl << "## " << group << endl << endl;
            file << "| # | Test | Input | Expected | Actual | Result |" << endl;
            file << "|---|------|-------|----------|--------|--------|" << endl;
        }
        file << "| " << (i + 1) << " | " << names[i] << " | " << inputs[i] << " | " << expected[i] << " | " << actual[i]
             << " | " << (passed[i] ? "PASS" : "**FAIL**") << " |" << endl;
    }
    file.close();
    return true;
}
