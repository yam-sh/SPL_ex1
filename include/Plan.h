#pragma once
#include <vector>
#include "Facility.h"
#include "Settlement.h"
#include "SelectionPolicy.h"
#include "Auxiliary.h"

using namespace std;
using std::vector;

enum class PlanStatus {
    AVALIABLE,
    BUSY,
};

class Plan {
    public:
        Plan(const int planId, const Settlement &settlement, SelectionPolicy *selectionPolicy, const vector<FacilityType> &facilityOptions);
        const int getlifeQualityScore() const;
        const int getEconomyScore() const;
        const int getEnvironmentScore() const;
        void setSelectionPolicy(SelectionPolicy *selectionPolicy);
        void step();
        void printStatus();
        const vector<Facility*>& getFacilities() const;
        void addFacility(Facility* facility);
        const string toString() const;
        const string toStringShort() const;
        const string selectionPolicyToString() const;

        // aid function
        bool sameSelectionPolicy (SelectionPolicy* selectionPolicy);


        //rule of 5
        Plan(const Plan &other);
        Plan(Plan &&other);
        Plan& operator=(const Plan &other) = delete;
        Plan& operator=(Plan &&other) = delete;
        ~Plan();

    private:
        int plan_id;
        const Settlement &settlement;
        SelectionPolicy *selectionPolicy; //What happens if we change this to a reference?
        PlanStatus status;
        vector<Facility*> facilities;
        vector<Facility*> underConstruction;
        const vector<FacilityType> &facilityOptions;
        int life_quality_score, economy_score, environment_score;
};