#include "Auxiliary.h"
#include "Action.h"

using std::cout;

/*
This is a 'static' method that receives a string(line) and returns a vector of the string's arguments.

For example:
parseArguments("settlement KfarSPL 0") will return vector with ["settlement", "KfarSPL", "0"]

To execute this method, use Auxiliary::parseArguments(line)
*/
std::vector<std::string> Auxiliary::parseArguments(const std::string& line) {
    std::vector<std::string> arguments;
    std::istringstream stream(line);
    std::string argument;

    while (stream >> argument) {
        arguments.push_back(argument);
    }

    return arguments;
}


vector<string> Auxiliary::parseConfigFile(const string& configurationFile){
    ifstream inputFile(configurationFile);  // Open file for reading as "inputFile"
    vector<string> commands;
    


    if (!inputFile.is_open()) {
        commands.push_back("load_error");
    } else {
        // Check if the file is empty
        inputFile.seekg(0, ios::end);  // Move to the end of the file
        if (inputFile.tellg() == 0) {  // If the position is 0, file is empty
            commands.push_back("empty_file");
        } else {
            // Reset to beginning and read the file line by line
            inputFile.seekg(0, ios::beg);
            string line;
            while (getline(inputFile, line)) {
                commands.push_back(line);
            }
        }
        inputFile.close();  // Close the file
    }
    return commands;
}

// changes
const string Auxiliary::settlementTypeToString(SettlementType type){
    switch (type) {
        case SettlementType::VILLAGE: return "0";
        case SettlementType::CITY: return "1";
        case SettlementType::METROPOLIS: return "2";
        default: return "Invalid SettlementType";
    }
}

const string Auxiliary::facilityCategoryToString(FacilityCategory category){
    switch (category) {
        case FacilityCategory::LIFE_QUALITY: return "LIFE_QUALITY";
        case FacilityCategory::ECONOMY: return "ECONOMY";
        case FacilityCategory::ENVIRONMENT: return "ENVIRONMENT";
        default: return "Invalid FacilityCategory";
    }
}

const string Auxiliary::facilityStatusToString(FacilityStatus status){
    switch (status) {
        case FacilityStatus::UNDER_CONSTRUCTIONS: return "UNDER_CONSTRUCTION";
        case FacilityStatus::OPERATIONAL: return "OPERATIONAL";
        default: return "Invalid FacilityStatus";
    }
}

const string Auxiliary::planStatusToString (PlanStatus status) {
    switch (status) {
        case PlanStatus::AVALIABLE: return "AVALIABLE";
        case PlanStatus::BUSY: return "BUSY";
        default: return "Invalid PlanStatus";
    }
}

const string Auxiliary::actionStatusToString(ActionStatus status){
    switch (status)
    {
        case ActionStatus::COMPLETED: return "COMPLETED";
        case ActionStatus::ERROR : return "ERROR";
        default: return "Invalid ActionStatus";
    }
}

SettlementType Auxiliary::createSettlementType(const string& sType){
    SettlementType type;
    switch (stoi(sType)){
        case 0:
            type = SettlementType::VILLAGE;
            break;
        case 1:
            type = SettlementType::CITY;
            break;
        case 2:
            type = SettlementType::METROPOLIS;
            break;
        default:
            type = SettlementType::ERROR;
            break;
    }
    return type;
}

FacilityCategory Auxiliary::createFacilityCategory(const string& sCategory){
    FacilityCategory category;
    switch (stoi(sCategory)){
        case 0:
            category = FacilityCategory::LIFE_QUALITY;
            break;
        case 1:
            category = FacilityCategory::ECONOMY;
            break;
        case 2:
            category = FacilityCategory::ENVIRONMENT;
            break;
        default:
            category = FacilityCategory::ERROR;
            break;
    }
    return category;
}

SelectionPolicy* Auxiliary::createSelectionPolicy (const string &sPolicy){
    SelectionPolicy* newPolicy;
    if(sPolicy == "nve"){
        newPolicy = new NaiveSelection();
    } else if(sPolicy == "bal"){
        newPolicy = new BalancedSelection(0,0,0);
    } else if(sPolicy == "eco"){
        newPolicy = new EconomySelection();
    } else if(sPolicy == "env"){
        newPolicy = new SustainabilitySelection();
    } else {
        return nullptr;
    }
    return newPolicy;
}


int Auxiliary:: findDiff(int a, int b, int c) {
    int min = a;
    int max = b;
    if (a>b) {
        min = b;
        max = a;
    }
    if (c<min)
        min = c;
    else if (max < c)
        max = c;
    return (max-min);
}
