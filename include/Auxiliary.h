#pragma once
#include <iostream>
#include <sstream>
#include <fstream> 
#include <vector>
#include <string>
#include "Settlement.h"
#include "Facility.h"
#include "Plan.h"
#include "SelectionPolicy.h"

enum class PlanStatus;
enum class ActionStatus;

using std::string;
using std::vector;

class Auxiliary{
    public:
        static std::vector<std::string> parseArguments(const std::string& line);
        static vector<string> parseConfigFile(const string& configurationFile);  // returns vector of lines from the file.

        //Complex variable types toString defines:
        static const string settlementTypeToString(SettlementType type);
        static const string facilityCategoryToString(FacilityCategory category);
        static const string facilityStatusToString(FacilityStatus category);
        static const string planStatusToString(PlanStatus status);
        static const string actionStatusToString(ActionStatus status);

        // Instace creators for not copying code.
        static SettlementType createSettlementType(const string& sType);
        static SelectionPolicy* createSelectionPolicy(const string& sPolicy);
        static FacilityCategory createFacilityCategory(const string& sCategory);

        //aid function that finds the difference between MIN and MAX values
        static int findDiff(int a, int b, int c);
};




