// include guard
#ifndef CALL_H
#define CALL_H

#include "EuropeanOption.h"

// Call inherits from EuropeanOption (so also from Option).
// This is where the payoff finally gets a formula, so Call is not abstract anymore
// and we can create Call objects in the main.
class Call : public EuropeanOption {
public:
    Call(double strike, double maturity);

    // same signature as the pure virtual payoff of Option, so this one replaces it
    double payoff(double spot) const;
};

#endif
