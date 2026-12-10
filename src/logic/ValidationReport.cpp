#include "ValidationReport.h"

ValidationReport::ValidationReport()
{
    count = 0;
    prefix = "";
}

void ValidationReport::clear()
{
    count = 0;
    prefix = "";
}

void ValidationReport::setPrefix(const string& text)
{
    prefix = text;
}

void ValidationReport::add(const string& name, bool passed, const string& detail)
{
    if (count >= MAX_CHECKS)
    {
        return;
    }
    names[count] = prefix + name;
    details[count] = detail;
    results[count] = passed;
    count++;
}

int ValidationReport::size() const
{
    return count;
}

string ValidationReport::getName(int index) const
{
    if (index < 0 || index >= count)
    {
        return "";
    }
    return names[index];
}

string ValidationReport::getDetail(int index) const
{
    if (index < 0 || index >= count)
    {
        return "";
    }
    return details[index];
}

bool ValidationReport::getResult(int index) const
{
    if (index < 0 || index >= count)
    {
        return false;
    }
    return results[index];
}

bool ValidationReport::allPassed() const
{
    for (int i = 0; i < count; i++)
    {
        if (!results[i])
        {
            return false;
        }
    }
    return true;
}

int ValidationReport::passedCount() const
{
    int passed = 0;
    for (int i = 0; i < count; i++)
    {
        if (results[i])
        {
            passed++;
        }
    }
    return passed;
}
