#include "TestRunner.h"
#include "AlgorithmTests.h"
#include "CampaignTests.h"
#include "EvidenceWriter.h"
#include <iostream>

using namespace std;

int main()
{
    cout << "Vault Heist: The Escape Network - logic tests (no SFML)" << endl;
    TestRunner runner;
    AlgorithmTests algorithms(runner);
    algorithms.runAll();
    CampaignTests campaign(runner, "data/levels");
    campaign.runAll();
    runner.printSummary();
    runner.writeReport("docs/TEST_REPORT.md");
    EvidenceWriter evidence;
    if (evidence.write("data/levels", "docs/EXECUTION_EVIDENCE.md"))
    {
        cout << "Execution evidence written to docs/EXECUTION_EVIDENCE.md" << endl;
    }
    if (runner.getPassed() == runner.getCount())
    {
        return 0;
    }
    return 1;
}
