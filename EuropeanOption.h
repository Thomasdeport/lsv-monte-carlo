// include guard, same idea as in Option.h
#ifndef EUROPEANOPTION_H
#define EUROPEANOPTION_H

// we need the definition of the base class before defining the derived class
#include "Option.h"

// ": public Option" = EuropeanOption inherits from Option (it gets getStrike, getMaturity...).
// A European option is one specific type of option that can only be exercised at maturity.
// Compared to Option there is nothing new to store. We could also add other subclasses
// of Option next to it if we wanted to (American option, Asian option...).
// It's just the middle level between Option and Call / Put.
// It doesn't define payoff, so it is still abstract.
class EuropeanOption : public Option {
public:
    EuropeanOption(double strike, double maturity);
};

#endif
