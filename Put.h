// include guard
#ifndef PUT_H
#define PUT_H

#include "EuropeanOption.h"

// Same thing as Call, only the payoff changes.
class Put : public EuropeanOption {
public:
    Put(double strike, double maturity);

    double payoff(double spot) const;
};

#endif
