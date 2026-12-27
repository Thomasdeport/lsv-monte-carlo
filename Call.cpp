#include "Call.h"

#include <algorithm> 

// Just passes strike and maturity up to the parent constructor.
Call::Call(double strike, double maturity) : EuropeanOption(strike, maturity) {}

// Call = max(S_T - K, 0)

double Call::payoff(double spot) const {
    // strike is private in Option, so we go through getStrike()
    return std::max(spot - getStrike(), 0.0);
}
