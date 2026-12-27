#include "Option.h"

// "Option::" tells the compiler that we are writing the methods declared in the class Option.
Option::Option(double strike, double maturity) {

    // this->strike is the attribute, strike alone is the parameter (they have the same name) so we use this for the declaration
    this->strike = strike;
    this->maturity = maturity;
}

double Option::getStrike() const {
    return strike;
}

double Option::getMaturity() const {
    return maturity;
}
