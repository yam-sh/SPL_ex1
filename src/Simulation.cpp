#include "Simulation.h"

using namespace std;

extern Simulation* backup;

Simulation::Simulation(const string &configFilePath): isRunning(false), planCounter(0), actionsLog(), plans(), settlements(), facilitiesOptions(){
    vector<string> commands = Auxiliary::parseConfigFile(configFilePath);
    if(commands[0] == "load_error"){
    cout << "Loading file has failed.\n" << "Empty simulation begun.\n" << endl;
    return;
    }

    for(size_t i=0; i< commands.size(); i++){
        vector<string> args = Auxiliary::parseArguments(commands[i]);

        string command = args[0];
        if(command == "settlement"){
            Settlement* newSet = new Settlement(args[1],Auxiliary::createSettlementType(args[2]));
            if (!addSettlement(newSet)){
                delete newSet;
            }
        } else if(command == "facility"){
            FacilityType newFac(args[1],Auxiliary::createFacilityCategory(args[2]),stoi(args[3]),stoi(args[4]),stoi(args[5]),stoi(args[6]));
            addFacility(newFac);

        } else if(command == "plan"){
            SelectionPolicy* newPolicy = Auxiliary::createSelectionPolicy(args[2]);
            if (isSettlementExists(args[1])){
                addPlan(getSettlement(args[1]), newPolicy);
            }
        }
    }
}

void Simulation::start(){
    open();
    cout << "The simulation has started" << "\n" << endl;
    while(isRunning){
        string line;
        getline(cin,line);
        vector<string> args = Auxiliary::parseArguments(line);
        if (args.empty()) {
            continue;
        }
        string command = args[0];
        BaseAction* action = nullptr;

        if(command == "close"){
            action = new Close;
        } else if(command == "planStatus"){
            if(args.size() != 2){
                cout << "Wrong syntax! \nIllegal number of argumemts. Command did not executed.\n" << endl;
                continue;
            }
            int plan_Id = stoi(args[1]);
            action = new PrintPlanStatus(plan_Id);
        } else if(command == "plan"){
            if(args.size() != 3){
                cout << "Wrong syntax! \nIllegal number of argumemts. Command did not executed.\n" << endl;
                continue;
            }
            action = new AddPlan(args[1],args[2]);
        } else if(command == "settlement"){
            if(args.size() != 3){
                cout << "Wrong syntax! \nIllegal number of argumemts. Command did not executed.\n" << endl;
                continue;
            }
            SettlementType type = Auxiliary::createSettlementType(args[2]);
            action = new AddSettlement(args[1],type);
        } else if(command == "facility"){
            if(args.size() != 7){
                cout << "Wrong syntax! \nIllegal number of argumemts. Command did not executed.\n" << endl;
                continue;
            }
            FacilityCategory category = Auxiliary::createFacilityCategory(args[2]);
            action = new AddFacility(args[1],category,stoi(args[3]),stoi(args[4]),stoi(args[5]),stoi(args[6]));
        } else if(command == "log"){
            action = new PrintActionsLog;
        } else if(command == "step") {
            if(args.size() != 2){
                cout << "Wrong syntax! \nIllegal number of argumemts. Command did not executed.\n" << endl;
                continue;
            }
            action = new SimulateStep(stoi(args[1]));
        } else if(command == "changePolicy"){
            action = new ChangePlanPolicy(stoi(args[1]),args[2]);
        }
        else if(command == "backup"){
            action = new BackupSimulation();
        }
        else if(command == "restore"){
            action = new RestoreSimulation();
        }
        else {
            cout << "Unknown command." << endl;
        }

        if(action != nullptr){
            action->act(*this);
            if(action->toString() != "log"){
                addAction(action);
           } else {
                delete(action);
            }
        }    
        cout << "\n";
    }
}

void Simulation::addPlan(const Settlement& settlement, SelectionPolicy* selectionPolicy){
    Plan newPlan(planCounter,settlement,selectionPolicy,facilitiesOptions);
    plans.push_back(move(newPlan));
    planCounter++;
}

void Simulation::addAction(BaseAction *action){
    actionsLog.push_back(move(action));
}

bool Simulation::addSettlement(Settlement* settlement){
    for (size_t i = 0; i < settlements.size(); i++){
        if (settlements[i]->getName() == settlement->getName()){
            return false;
        }
    }
    settlements.push_back(settlement);
    return true;
}

bool Simulation::addFacility(FacilityType facility){
    for (size_t i = 0; i < facilitiesOptions.size(); i++){
        if (facilitiesOptions[i].getName() == facility.getName()){
            return false;
        }
    }
    facilitiesOptions.emplace_back(move(facility));
    return true;
}

bool Simulation::isSettlementExists(const string &settlementName){
    for(Settlement* currSet:settlements){
        if(settlementName == currSet->getName()){
            return true;
        }
    }
    return false;
}

Settlement& Simulation::getSettlement(const string &settlementName){
    for(Settlement* currSet:settlements){
        if(settlementName == currSet->getName()){
            return *currSet;
        }
    }
    // will never happen since we test first to make sure the settlement exists
    return *settlements[0];
}

Plan& Simulation::getPlan(const int planID){
    return plans[planID];
}

void Simulation::step(){
    for (size_t i = 0; i < plans.size(); i++) {
        plans[i].step();
    }
}

void Simulation::close(){
    for(Plan& plan:plans){
        cout << plan.toStringShort() << endl;
    }
    isRunning = false;
}

void Simulation::open(){
    isRunning = true;
}

//aid funtions
const int Simulation::getPlanCounter(){
    return planCounter;
}

const vector<BaseAction*> Simulation::getActions(){
    return actionsLog;
}

//rule of 5
Simulation:: Simulation(const Simulation &other):
   isRunning (other.isRunning),
   planCounter (other.planCounter),
   actionsLog (),
   plans (other.plans),
   settlements (),
   facilitiesOptions (other.facilitiesOptions){
        actionsLog.reserve(other.actionsLog.size());
        settlements.reserve(other.settlements.size());
        for (size_t i = 0; i <  other.actionsLog.size(); i++){
            actionsLog.push_back(other.actionsLog[i]->clone());
        }
        for (size_t i = 0; i <  other.settlements.size(); i++){
            settlements.push_back(other.settlements[i]->clone());
        }
};

Simulation:: Simulation(Simulation &&other):
   isRunning (other.isRunning),
   planCounter (other.planCounter),
   actionsLog (move(other.actionsLog)),
   plans (move(other.plans)),
   settlements (move(other.settlements)),
   facilitiesOptions (move(other.facilitiesOptions)){
        other.isRunning = false;
        other.planCounter = 0;
        other.plans.clear();
        other.settlements.clear();
        other.facilitiesOptions.clear();
        other.actionsLog.clear();
   };


// Copy Assignment Operator
Simulation &Simulation::operator=(const Simulation &other) {
    if (this == &other) return *this; 

    // actionLog handling
    for(BaseAction* action:actionsLog){ // correct
        delete action;
    }
    actionsLog.clear();

    actionsLog.reserve(other.actionsLog.size());
    for(BaseAction* otherAction:other.actionsLog){
            actionsLog.push_back(otherAction->clone());
    }

    // settlements handling
    for(size_t i =0 ; i<settlements.size();i++)
    {
        if(i>=other.settlements.size())
            delete settlements[i] ;
    }
    settlements.resize(other.settlements.size());

    settlements.reserve(other.settlements.size());
    for(Settlement* otherSet:other.settlements){
        settlements.push_back(otherSet->clone());
    }

    plans.clear();
    plans.reserve(other.plans.size());
    for(Plan otherPlan:other.plans){
        plans.push_back(otherPlan);
    }

    // facilityOptions handling
    facilitiesOptions.clear();
    facilitiesOptions.reserve(other.facilitiesOptions.size());
    for(FacilityType otherFac:other.facilitiesOptions){
        facilitiesOptions.push_back(FacilityType(otherFac));
    }

    // premitive types handling
    isRunning = other.isRunning;
    planCounter = other.planCounter;

    return *this;
}

Simulation& Simulation:: operator=(Simulation &&other){
    if (this != &other) {
        for (size_t i = 0; i < actionsLog.size(); i++){
            delete actionsLog[i];
        }
        for (size_t i = 0; i < settlements.size(); i++){
            delete settlements[i];
        }
        settlements.clear();
        plans.clear();
        facilitiesOptions.clear();
        actionsLog.clear();

        isRunning = other.isRunning;
        planCounter = other.planCounter;
        actionsLog = std::move(other.actionsLog);
        plans = std::move(other.plans);
        settlements = std::move(other.settlements);
        facilitiesOptions = std::move(other.facilitiesOptions);

        other.isRunning = false;
        other.planCounter = 0;
        other.plans.clear();
        other.facilitiesOptions.clear();
        other.settlements.clear();
        other.actionsLog.clear();
        }
    return *this;
}


Simulation:: ~Simulation(){
    for (size_t i = 0; i <  actionsLog.size(); i++){
        delete actionsLog[i]; 
    }
    for (size_t i = 0; i <  settlements.size(); i++){
        delete settlements[i]; 
    }
    settlements.clear();
    actionsLog.clear();
    plans.clear();
    facilitiesOptions.clear();
}
