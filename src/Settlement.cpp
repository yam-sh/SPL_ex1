#include "Settlement.h"
#include "Auxiliary.h"
#include <string>

Settlement::Settlement(const string &name, SettlementType type) : name(name), type(type) {}

const string& Settlement::getName() const{
    return name;
}

SettlementType Settlement::getType() const{
    return type;
}

const string Settlement::toString() const{
    return name + " " + Auxiliary::settlementTypeToString(type);
}

//aid function
Settlement* Settlement:: clone() const {
    return new Settlement (*this);
}

