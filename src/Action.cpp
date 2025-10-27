#include <Action.h>

using std::endl;
using std::cout;
using std::string;

class Simulation;
extern Simulation* backup; 

BaseAction::BaseAction() : errorMsg(""), status(ActionStatus::ERROR){}

void BaseAction::complete(){
    status = ActionStatus::COMPLETED;
}

void BaseAction::error(string errorMsg){
    this->errorMsg = errorMsg;
}

const string& BaseAction::getErrorMsg() const{
    return errorMsg;
}

ActionStatus BaseAction::getStatus() const {
    return status;
}



// class SimulateStep
SimulateStep::SimulateStep(const int numOfSteps) : numOfSteps(numOfSteps) {}

void SimulateStep::act(Simulation &simulation) {
    for (int i = 0; i < numOfSteps; i++) {
        simulation.step();
    }
    complete();
}

    const string SimulateStep::toString() const {
        return "step " + to_string(numOfSteps) + " ";
    }
    
    SimulateStep* SimulateStep::clone() const {
        return new SimulateStep(*this);
    }


// class AddPlan
AddPlan:: AddPlan(const string &settlementName, const string &selectionPolicy):
    settlementName(settlementName), selectionPolicy(selectionPolicy){}

void AddPlan:: act(Simulation &simulation) {
    SelectionPolicy* newPolicy = Auxiliary:: createSelectionPolicy(selectionPolicy);
    if (!simulation.isSettlementExists(settlementName) || newPolicy == nullptr){
        error("Error: Cannot create this plan");
        cout << getErrorMsg() << endl;
    } else {
        if (simulation.isSettlementExists(settlementName)){
            simulation.addPlan(simulation.getSettlement(settlementName), newPolicy);
            complete();
        }
    }
}
const string AddPlan:: toString() const{
    return "plan " + settlementName + " " + selectionPolicy + " "; 
}

AddPlan *AddPlan:: clone() const{
    return new AddPlan (*this);
}


// class AddSettlement
AddSettlement:: AddSettlement(const string &settlementName,SettlementType settlementType):
settlementName(settlementName), settlementType(settlementType){}

void AddSettlement:: act(Simulation &simulation){
    if(settlementType == SettlementType::ERROR){
        error("Error: Invalid SettlementType!");
    } else {
        Settlement* settlement = new Settlement(settlementName,settlementType);
        if (simulation.addSettlement(settlement)){
            complete();
        } else {
            delete(settlement);
            error("Error: Settlement already exists");
        }
    }
    if(getErrorMsg() != ""){
        cout << getErrorMsg() << endl;
    }
}

AddSettlement *AddSettlement:: clone() const{
    return new AddSettlement (*this);
}
const string AddSettlement:: toString() const{
    return "settlement " + settlementName + " " + Auxiliary::settlementTypeToString(settlementType) + " " ; 
}


// class AddFacility
AddFacility:: AddFacility(const string &facilityName, const FacilityCategory facilityCategory, const int price, 
const int lifeQualityScore, const int economyScore, const int environmentScore):
    facilityName (facilityName), facilityCategory (facilityCategory), price(price), lifeQualityScore(lifeQualityScore), economyScore(economyScore), environmentScore(environmentScore){};

void AddFacility:: act(Simulation &simulation){
    if(facilityCategory == FacilityCategory::ERROR){
        error("Error: Invalid FacilityCategory!");
    } else {
        if (simulation.addFacility(FacilityType(facilityName, facilityCategory, price, lifeQualityScore, economyScore, environmentScore))){
            complete();
        } else {
            error("Error: Facility already exists");
        }
    }

    if(getErrorMsg() != ""){
        cout << getErrorMsg() << endl;
    }
}       

AddFacility *AddFacility:: clone() const {
    return new AddFacility (*this);
}

const string AddFacility:: toString() const{
        return "facility " + facilityName + " " + Auxiliary::facilityCategoryToString(facilityCategory) + " " + to_string(price) + " " + to_string(lifeQualityScore) + " " + to_string(economyScore) + " " + to_string(environmentScore) + " ";

};

//class PrintPlanStatus
PrintPlanStatus::PrintPlanStatus (int planId): planId(planId){}

void PrintPlanStatus::act(Simulation &simulation){
    if(planId >= simulation.getPlanCounter()){
        error("Error: Plan doesn't exist.");
        cout << getErrorMsg() << endl;
    } else {
        cout << simulation.getPlan(planId).toString() << endl;
        complete();
    }
}

const string PrintPlanStatus::toString() const {
    return "planStatus " + to_string(planId) + " ";
}

PrintPlanStatus* PrintPlanStatus::clone() const {
    return new PrintPlanStatus(*this); // Creates a copy of the current object
}

// class ChangePlanPolicy
ChangePlanPolicy:: ChangePlanPolicy(const int planId, const string &newPolicy): planId(planId), newPolicy(newPolicy){}

void ChangePlanPolicy:: act(Simulation &simulation){
    string output = "planID: " + to_string(planId) + "\n" +
                    "previousPolicy: " + simulation.getPlan(planId).selectionPolicyToString() + "\n";
    SelectionPolicy* pNewPolicy = Auxiliary::createSelectionPolicy(newPolicy);
    if (planId >= simulation.getPlanCounter() || pNewPolicy == nullptr || simulation.getPlan(planId).sameSelectionPolicy(pNewPolicy)){  // planId >= planCounter is checked first so we wont get segFault when using getPlan.
        error("Error: Cannot change selection policy");
        if (pNewPolicy != nullptr){
            delete pNewPolicy;
            pNewPolicy = nullptr;
        }
        cout << getErrorMsg() << endl;
    } else {
        simulation.getPlan(planId).setSelectionPolicy(pNewPolicy);
        complete();
        output += "newPolicy: " + simulation.getPlan(planId).selectionPolicyToString();
        cout << output << endl;
    }
}


ChangePlanPolicy *ChangePlanPolicy:: clone() const{
    return new ChangePlanPolicy(*this);
}

const string ChangePlanPolicy:: toString() const{
    return "changePolicy ";
}

// class PrintActionLog
PrintActionsLog::PrintActionsLog(){}

void PrintActionsLog::act(Simulation& simulation){
    vector<BaseAction*> actions = simulation.getActions();
    for(BaseAction* action:actions){
        cout << action->toString() << Auxiliary::actionStatusToString(action->getStatus()) << endl;
    }
}

PrintActionsLog* PrintActionsLog::clone() const {
    return new PrintActionsLog(*this);
}

const string PrintActionsLog::toString() const {
    return "log";
}


// class Close
Close::Close(){}

void Close::act(Simulation &simulation){
    simulation.close();
}

Close* Close::clone() const {
    return new Close(*this);
}

const string Close::toString() const {
    return "close ";
}


// class BackupSimulation 
BackupSimulation:: BackupSimulation() {

};

void BackupSimulation :: act(Simulation &simulation){
    if (backup != nullptr){
        delete backup;
    }
    backup = new Simulation (simulation);
    complete();
}

BackupSimulation *BackupSimulation:: clone() const{
    return new BackupSimulation (*this);
}

const string BackupSimulation:: toString() const{
    return "backup ";
}


// class RestoreSimulation
RestoreSimulation:: RestoreSimulation(){
}

void RestoreSimulation:: act(Simulation &simulation){
    if (backup == nullptr){
        error ("Error: No backup available");
        cout << getErrorMsg() << endl;
    } else {
        simulation = *backup;
        complete();
    }
}

RestoreSimulation *RestoreSimulation:: clone() const{
    return new RestoreSimulation(*this);
}

const string RestoreSimulation:: toString() const{
    return "restore ";
}


