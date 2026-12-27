#include "EuropeanOption.h"

// strike and maturity are private in Option, so we can't set them here.
// Instead we call the constructor of Option after the ":" and it does it for us.
EuropeanOption::EuropeanOption(double strike, double maturity) : Option(strike, maturity) {}
