#include "Put.h"

#include <algorithm>  // for std::max

// same as Call: the parent constructor stores strike and maturity
Put::Put(double strike, double maturity) : EuropeanOption(strike, maturity) {}

// Put = max(K - S_T, 0)
double Put::payoff(double spot) const {
    return std::max(getStrike() - spot, 0.0);
}
