#include "LSVModel.h"

#include <algorithm> 
#include <cmath>    

using namespace std;

// HestonModel and Matrix don't have a constructor without arguments,
// so heston and leverageMatrix have to be built in the list after the ":"
// (before the body runs). The table starts as a dummy 1x2 matrix, that will be replaced in the bonus. 
LSVModel::LSVModel(double initialSpot, double r, double q, HestonModel heston, LocalVolatility localVol)
    : heston(heston), leverageMatrix(1, 2) {
    this->initialSpot = initialSpot;
    this->r = r;
    this->q = q;
    this->localVol = localVol;
    useEstimatedLeverage = false;
}

// bonus: we give the estimated (S, L) table to the model
// The table is stored in leverageMatrix, and getLeverage will then use it
void LSVModel::setLeverageMatrix(Matrix matrix) {
    leverageMatrix = matrix;
    useEstimatedLeverage = true;
}

double LSVModel::getLeverage(double t, double spot) const {
    // main part of the project: constant leverage
    if (!useEstimatedLeverage) {
        return 1.0;
    }

    // Linear interpolation in the (S, L) table.
    // t is not used because I only estimated the table at one specific date,
    // the (void) just stops the compiler from warning about an unused parameter.
    (void)t;
    int n = leverageMatrix.getRows();

    // outside the grid we keep the value of the closest edge
    if (spot <= leverageMatrix.get(0, 0)) {
        return leverageMatrix.get(0, 1);
    }
    if (spot >= leverageMatrix.get(n - 1, 0)) {
        return leverageMatrix.get(n - 1, 1);
    }

    // find the two grid points around spot and operate a linear interpolation
    for (int i = 0; i < n - 1; i++) {
        double s0 = leverageMatrix.get(i, 0);
        double s1 = leverageMatrix.get(i + 1, 0);
        if (spot <= s1) {
            double w = (spot - s0) / (s1 - s0);  // between 0 and 1
            return (1.0 - w) * leverageMatrix.get(i, 1) + w * leverageMatrix.get(i + 1, 1);
        }
    }
    return leverageMatrix.get(n - 1, 1);
}

// exponential scheme from the assignment:
// S_{n+1} = S_n exp[(r - q - 1/2 L^2 V_n^+) dt + L sqrt(V_n^+) sqrt(dt) Z_S]
// (taking the exp means S can never become negative)
double LSVModel::evolveSpot(double spot, double variance, double ZS, double dt, double t) {
    double vPlus = max(variance, 0.0);
    double L = getLeverage(t, spot);
    double drift = (r - q - 0.5 * L * L * vPlus) * dt;
    double diffusion = L * sqrt(vPlus) * sqrt(dt) * ZS;
    return spot * exp(drift + diffusion);
}


// getters for the private attributes, used in the main to print them
HestonModel LSVModel::getHeston() const {
    return heston;
}

LocalVolatility LSVModel::getLocalVol() const {
    return localVol;
}

double LSVModel::getInitialSpot() const {
    return initialSpot;
}

double LSVModel::getRate() const {
    return r;
}
