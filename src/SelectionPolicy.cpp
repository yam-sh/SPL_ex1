#include "SelectionPolicy.h"
#include "Auxiliary.h"

// class NaiveSelection
NaiveSelection::NaiveSelection() : lastSelectedIndex(-1) {};

const FacilityType& NaiveSelection:: selectFacility(const vector<FacilityType>& facilitiesOptions) {
        lastSelectedIndex = (lastSelectedIndex + 1) % facilitiesOptions.size();
        return facilitiesOptions[lastSelectedIndex];
    };

const string NaiveSelection:: toString() const {
    return "nve";
}

NaiveSelection *NaiveSelection :: clone() const {
    return new NaiveSelection (*this);
}

// class BalancedSelection
BalancedSelection :: BalancedSelection(int LifeQualityScore, int EconomyScore, int EnvironmentScore): 
    LifeQualityScore(LifeQualityScore), EconomyScore (EconomyScore), EnvironmentScore(EnvironmentScore) {};

const FacilityType&BalancedSelection:: selectFacility(const vector<FacilityType>& facilitiesOptions) {
        int minIndex = 0;
        int diff = Auxiliary::findDiff(LifeQualityScore + facilitiesOptions[0].getLifeQualityScore(), 
            EconomyScore + facilitiesOptions[0].getEconomyScore(), EnvironmentScore + facilitiesOptions[0].getEnvironmentScore());
        for (size_t i = 1; i < facilitiesOptions.size(); i++){
            int tmpDiff = Auxiliary::findDiff(LifeQualityScore + facilitiesOptions[i].getLifeQualityScore(), 
            EconomyScore + facilitiesOptions[i].getEconomyScore(), EnvironmentScore + facilitiesOptions[i].getEnvironmentScore());
            if (tmpDiff < diff){
                diff = tmpDiff;
                minIndex = i;
            }   
        }
        LifeQualityScore = LifeQualityScore + facilitiesOptions[minIndex].getLifeQualityScore();
        EconomyScore = EconomyScore + facilitiesOptions[minIndex].getEconomyScore();
        EnvironmentScore = EnvironmentScore + facilitiesOptions[minIndex].getEnvironmentScore();
        return facilitiesOptions[minIndex];
};

const string BalancedSelection:: toString() const {
    return "bal";
};

BalancedSelection *BalancedSelection ::clone() const {
    return new BalancedSelection (*this);
};

//class EconomySelection
EconomySelection::EconomySelection() : lastSelectedIndex(-1) {};

const FacilityType& EconomySelection :: selectFacility(const vector<FacilityType>& facilitiesOptions) {
    lastSelectedIndex = (lastSelectedIndex + 1) % facilitiesOptions.size();
    while ((size_t) lastSelectedIndex < facilitiesOptions.size() && facilitiesOptions[lastSelectedIndex].getCategory() != FacilityCategory::ECONOMY){
        lastSelectedIndex = (lastSelectedIndex + 1) % facilitiesOptions.size();
    }
    return facilitiesOptions[lastSelectedIndex];
};

const string EconomySelection :: toString() const {
    return "eco";
}

EconomySelection *EconomySelection :: clone() const {
    return new EconomySelection (*this);
};

// class SustainabilitySelection
SustainabilitySelection:: SustainabilitySelection(): lastSelectedIndex(-1) {};

const FacilityType&SustainabilitySelection:: selectFacility(const vector<FacilityType>& facilitiesOptions) {
    lastSelectedIndex = (lastSelectedIndex + 1) % facilitiesOptions.size();
    while ((size_t) lastSelectedIndex < facilitiesOptions.size() && facilitiesOptions[lastSelectedIndex].getCategory() != FacilityCategory::ENVIRONMENT){
        lastSelectedIndex = (lastSelectedIndex + 1) % facilitiesOptions.size();
    }
    return facilitiesOptions[lastSelectedIndex];
};

const string SustainabilitySelection :: toString() const {
    return "env";
}

SustainabilitySelection *SustainabilitySelection:: clone() const{
    return new SustainabilitySelection (*this);
    };



