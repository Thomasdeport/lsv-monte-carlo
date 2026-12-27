// include guard
#ifndef MONTECARLO_H
#define MONTECARLO_H

#include "LSVModel.h"
#include "Matrix.h"
#include "Option.h"

#include <random>
#include <vector>

// Monte Carlo engine: simulates all the paths of (S, V), keeps them in memory and then prices the options with them.
class MonteCarlo {
public:
    MonteCarlo(int numSimulations, int numSteps, double maturity, LSVModel model);

    void simulatePaths();

    // the option is passed as a "const Option&": (use of polymorphism).
    double priceOption(const Option& option);

    double getSpot(int pathIndex, int timeIndex) const;
    double getVariance(int pathIndex, int timeIndex) const;

    // bonus functions suggested in the assignment
    double computeConditionalExpectation(double targetSpot, double epsilon, int timeIndex);
    double computeLeverage(double t, double spot, double conditionalExpectation);
    void computeLeverageMatrix();
    double getInterpolatedLeverage(double t, double spot);

    Matrix getLeverageMatrix() const;
    LSVModel getModel() const;

private:
    int numSimulations;
    int numSteps;
    double dt;
    LSVModel model;
    std::mt19937 generator;  // random number generator from <random>

    // spots[i][n] = spot of path i at step n (same for variances).
    // A vector of vectors works like a 2D table that sizes itself.
    std::vector<std::vector<double>> spots;
    std::vector<std::vector<double>> variances;

    Matrix leverageMatrix;  // (S, L) table of the bonus
};

#endif
