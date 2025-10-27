#include "Plan.h"

Plan::Plan(const int planId, const Settlement &settlement, SelectionPolicy *selectionPolicy, const std::vector<FacilityType> &facilityOptions)
    :plan_id(planId), 
      settlement(settlement), 
      selectionPolicy(selectionPolicy), 
      status(PlanStatus::AVALIABLE), 
      facilities(),               
      underConstruction(),        
      facilityOptions(facilityOptions), 
      life_quality_score(0), 
      economy_score(0), 
      environment_score(0) {};

const int Plan:: getlifeQualityScore() const{
    return life_quality_score;
}

const int Plan:: getEconomyScore() const{
    return economy_score;
}

const int Plan:: getEnvironmentScore() const{
    return environment_score;
}

void Plan:: setSelectionPolicy(SelectionPolicy *selectionPolicy){
    delete this->selectionPolicy;
    this->selectionPolicy = selectionPolicy;
}

// aid function
bool Plan:: sameSelectionPolicy (SelectionPolicy* selectionPolicy){
    if ((dynamic_cast<NaiveSelection*>(this->selectionPolicy) && dynamic_cast<NaiveSelection*>(selectionPolicy))||
        (dynamic_cast<BalancedSelection*>(this->selectionPolicy) && dynamic_cast<BalancedSelection*>(selectionPolicy))||
        (dynamic_cast<EconomySelection*>(this->selectionPolicy) && dynamic_cast<EconomySelection*>(selectionPolicy))||
        (dynamic_cast<SustainabilitySelection*>(this->selectionPolicy) && dynamic_cast<SustainabilitySelection*>(selectionPolicy))){
           return true; 
        }       
    return false;
    }


void Plan:: step(){
    if (status == PlanStatus:: AVALIABLE){
        while (underConstruction.size() < (size_t)((int)settlement.getType() + 1)){
            if(selectionPolicy != nullptr){
                Facility* facToAdd = new Facility ((selectionPolicy->selectFacility(facilityOptions)), Plan:: settlement.getName());
                addFacility(facToAdd);
            }
        }
    }
    for (size_t  i = 0; i < underConstruction.size(); i++){
        if (underConstruction[i]->step() == FacilityStatus:: OPERATIONAL){
            addFacility(underConstruction[i]);
            life_quality_score = life_quality_score + underConstruction[i]->getLifeQualityScore();
            economy_score = economy_score + underConstruction[i]->getEconomyScore();
            environment_score = environment_score + underConstruction[i]->getEnvironmentScore();
            underConstruction.erase(underConstruction.begin() + i);
            i--; 
        }
    }
    if (underConstruction.size() < (size_t)((int)settlement.getType() + 1))
        status = PlanStatus:: AVALIABLE;
    else   
        status = PlanStatus:: BUSY;
}


void Plan:: printStatus(){
    cout << Auxiliary:: planStatusToString (Plan:: status) << endl;
}

const vector<Facility*> &Plan:: getFacilities() const {
    return facilities;
}

void Plan:: addFacility(Facility* facility){
            if (facility->getStatus() == FacilityStatus:: OPERATIONAL)
                facilities.push_back(facility);
            else if (facility->getStatus() == FacilityStatus::UNDER_CONSTRUCTIONS )
                underConstruction.push_back(facility);
        }

const string Plan:: toString() const{
    if(selectionPolicy != nullptr){
        string output = "planId:" + to_string(plan_id) + "\n" + "settlementName: " + settlement.getName() + "\n" +
            "planStatus: " + Auxiliary::planStatusToString(status) + "\n" +
            "selectionPolicy: " + selectionPolicy->toString() + "\n" +
            "LifeQuality_Score: " + to_string(getlifeQualityScore()) + "\n" +
            "Economy_Score: " + to_string(getEconomyScore()) + "\n" +
            "Environment_Score: " + to_string(getEnvironmentScore()) + "\n";
        for(Facility* facP: facilities){
            output += facP->toString() + "\n";
        }
        for(Facility* facP: underConstruction){
            output += facP->toString() + "\n";
        }
        return output;
    }
    return "";
}

const string Plan:: toStringShort() const{
    string output = "planId: " + to_string(plan_id) + "\n" + "settlementName: " + settlement.getName() + "\n" +
        "LifeQuality_Score: " + to_string(getlifeQualityScore()) + "\n" +
        "Economy_Score: " + to_string(getEconomyScore()) + "\n" +
        "Environment_Score: " + to_string(getEnvironmentScore()) + "\n";

    return output;
}

const string Plan:: selectionPolicyToString() const{
    if (dynamic_cast<NaiveSelection*>(this->selectionPolicy)){
        return "naive";
    }
    if (dynamic_cast<BalancedSelection*>(this->selectionPolicy)){
        return "balanced";
    }
    if (dynamic_cast<EconomySelection*>(this->selectionPolicy)){
        return "economy";
    }
    if (dynamic_cast<SustainabilitySelection*>(this->selectionPolicy)){
        return "sustainability";
    }
    return "";
}


//rule of 5
Plan:: Plan(const Plan &other): 
    plan_id(other.plan_id),    
    settlement(other.settlement), 
    selectionPolicy(other.selectionPolicy->clone()),
    status (other.status),
    facilities(),
    underConstruction(),
    facilityOptions(other.facilityOptions),
    life_quality_score(other.life_quality_score),
    economy_score(other.economy_score),
    environment_score(other.environment_score) {
        facilities.reserve(other.facilities.size());
        for (size_t i = 0; i <  other.facilities.size(); i++){
            facilities.push_back(other.facilities[i]->clone());
        }
        underConstruction.reserve(other.underConstruction.size());
        for (size_t i = 0; i <  other.underConstruction.size(); i++){
            underConstruction.push_back(other.underConstruction[i]->clone());
        }
    };

Plan:: Plan(Plan &&other):
    plan_id(other.plan_id),    
    settlement(std::move (other.settlement)), 
    selectionPolicy(other.selectionPolicy),
    status (std::move(other.status)),
    facilities(std::move(facilities)),
    underConstruction(std::move(underConstruction)),
    facilityOptions(std::move (other.facilityOptions)),
    life_quality_score(other.life_quality_score),
    economy_score(other.economy_score),
    environment_score(other.environment_score){
        other.selectionPolicy = nullptr;
        other.facilities.clear();
        other.underConstruction.clear();
    }

Plan:: ~ Plan() {
    if (selectionPolicy != nullptr){
        delete selectionPolicy;
        selectionPolicy = nullptr;
    }
    for (size_t i = 0; i <  facilities.size(); i++){
        delete facilities[i];
        facilities[i] = nullptr;
    }
    for (size_t i = 0; i <  underConstruction.size(); i++){
        delete underConstruction[i];
        underConstruction[i] = nullptr;
    }
    facilities.clear();
    underConstruction.clear();
}