#ifndef EVIDENCEWRITER_H
#define EVIDENCEWRITER_H

#include "../src/logic/LevelManager.h"
#include "../src/logic/StepList.h"
#include "../src/logic/AlgoResult.h"
#include "../src/logic/ValidationReport.h"
#include <fstream>
#include <string>

using namespace std;

class EvidenceWriter
{
private:
    LevelManager levels;

    void writeGraph(ofstream& file, const Graph& graph, int source, int target);
    void writeSteps(ofstream& file, const Graph& graph, const StepList& steps);
    void writeReport(ofstream& file, const ValidationReport& report);
    string stepState(const Graph& graph, const AlgoStep& step);

public:
    bool write(const string& levelFolder, const string& path);
};

#endif
