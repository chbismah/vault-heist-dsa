#ifndef VALIDATIONREPORT_H
#define VALIDATIONREPORT_H

#include <string>

using namespace std;

class ValidationReport
{
public:
    static const int MAX_CHECKS = 24;

private:
    string names[MAX_CHECKS];
    string details[MAX_CHECKS];
    bool results[MAX_CHECKS];
    int count;
    string prefix;

public:
    ValidationReport();
    void clear();
    void setPrefix(const string& text);
    void add(const string& name, bool passed, const string& detail);
    int size() const;
    string getName(int index) const;
    string getDetail(int index) const;
    bool getResult(int index) const;
    bool allPassed() const;
    int passedCount() const;
};

#endif
