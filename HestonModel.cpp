#include "HestonModel.h"

#include <algorithm> 
#include <cmath>    

using namespace std;


HestonModel::HestonModel(double kappa, double theta, double xi, double rho, double initialVariance) {
    this->kappa = kappa;//  attribute = parameter value passed by the user
    this->theta = theta;
    this->xi = xi;
    this->rho = rho;
    this->initialVariance = initialVariance;
}

// We use the Euler scheme truncated at 0, as in the assignment:
// V_{n+1} = max(0, V_n + kappa (theta - V_n^+) dt + xi sqrt(V_n^+) sqrt(dt) Z_V)
// with V_n^+ = max(V_n, 0). The max is needed because with Euler V could go
// slightly negative, and then sqrt(V) wouldn't make sense.
double HestonModel::evolveVariance(double variance, double ZV, double dt) {
    double vPlus = max(variance, 0.0);
    double next = variance + kappa * (theta - vPlus) * dt + xi * sqrt(vPlus) * sqrt(dt) * ZV;
    return max(0.0, next);
}

// getters for the private attributes, used in the main to print them

double HestonModel::getInitialVariance() const {
    return initialVariance;
}

double HestonModel::getRho() const {
    return rho;
}
