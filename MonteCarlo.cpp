#include "MonteCarlo.h"

#include <algorithm>  // min
#include <cmath>      // sqrt, exp, abs

using namespace std;

// model and leverageMatrix have no constructor without arguments, so like in LSVModel they are built after the ":"
// generator(42): fix the seed in case we need to repeat the pricing

MonteCarlo::MonteCarlo(int numSimulations, int numSteps, double maturity, LSVModel model)
    : model(model), generator(42), leverageMatrix(1, 2) {
    this->numSimulations = numSimulations;
    this->numSteps = numSteps;
    dt = maturity / numSteps;
}

void MonteCarlo::simulatePaths() {
    // the generator gives raw random integers, normal_distribution turns them into N(0,1)
    normal_distribution<double> normal(0.0, 1.0);

    // With Cholesky decomposition of the correl matrix:
    //   [Z_S]   [ 1            0        ] [Z_1]
    //   [Z_V] = [ rho   sqrt(1 - rho^2) ] [Z_2]
    // which gives Z_S = Z_1 and Z_V = rho Z_1 + sqrt(1 - rho^2) Z_2, so corr(Z_S, Z_V) = rho.
    double rho = model.getHeston().getRho();
    Matrix correlation(2, 2);
    correlation.set(0, 0, 1.0);
    correlation.set(0, 1, 0.0);
    correlation.set(1, 0, rho);
    correlation.set(1, 1, sqrt(1.0 - rho * rho));

    HestonModel heston = model.getHeston();  // local copy, used for the variance updates

    // N paths, each one with numSteps + 1 dates (t_0 to t_N)
    spots = vector<vector<double>>(numSimulations, vector<double>(numSteps + 1));
    variances = vector<vector<double>>(numSimulations, vector<double>(numSteps + 1));

    for (int i = 0; i < numSimulations; i++) {
        spots[i][0] = model.getInitialSpot();
        variances[i][0] = heston.getInitialVariance();

        for (int n = 0; n < numSteps; n++) {
            // two independent N(0,1), stored in a 2x1 matrix (column vector)
            Matrix Z(2, 1);
            Z.set(0, 0, normal(generator));
            Z.set(1, 0, normal(generator));

            Matrix correlated = correlation.multiply(Z);  // the matrix product of the assignment
            double ZS = correlated.get(0, 0);
            double ZV = correlated.get(1, 0);

            double t = n * dt;
            double S = spots[i][n];
            double V = variances[i][n];

            // careful: both updates must use V at step n, not the new one
            spots[i][n + 1] = model.evolveSpot(S, V, ZS, dt, t);
            variances[i][n + 1] = heston.evolveVariance(V, ZV, dt);
        }
    }
}

// price = e^{-rT} * average of the payoffs at maturity
// (we take the spot at the last step, so the option maturity has to be the simulation one)
double MonteCarlo::priceOption(const Option& option) {
    double sum = 0.0;
    for (int i = 0; i < numSimulations; i++) {
        sum += option.payoff(spots[i][numSteps]);
    }
    return exp(-model.getRate() * option.getMaturity()) * sum / numSimulations;
}

double MonteCarlo::getSpot(int pathIndex, int timeIndex) const {
    return spots[pathIndex][timeIndex];
}

double MonteCarlo::getVariance(int pathIndex, int timeIndex) const {
    return variances[pathIndex][timeIndex];
}

// Bonus part :  

// main equation: 
// sigma_loc^2(t, S) = L^2(t, S) E[V_t | S_t = S], so L = sigma_loc / sqrt(E[V_t | S_t = S]).
// The conditional expectation is estimated from the paths we already simulated (with L = 1).

// E[V_t | S_t ~ S]: average variance of the paths with |S_t - S| <= epsilon.
// If we get less than 100 paths, epsilon is multiplied by 1.5, but it can't go above 5.
double MonteCarlo::computeConditionalExpectation(double targetSpot, double epsilon, int timeIndex) {
    while (true) {
        double sum = 0.0;
        int count = 0;
        for (int i = 0; i < numSimulations; i++) {
            if (abs(spots[i][timeIndex] - targetSpot) <= epsilon) {
                sum += variances[i][timeIndex];
                count++;
            }
        }

        if (count >= 100 || epsilon >= 5.0) {
            if (count == 0) {
                return -1.0;  // no path at all, can't estimate anything
            }
            return sum / count;
        }
        epsilon = min(epsilon * 1.5, 5.0);
    }
}

// L(t, S) = sigma_loc(S) / sqrt(E[V_t | S_t = S])
double MonteCarlo::computeLeverage(double t, double spot, double conditionalExpectation) {
    (void)t;  // t is in the signature of the assignment but not needed here
    return model.getLocalVol().getLocalVolatility(spot) / sqrt(conditionalExpectation);
}

// I chose to estimate L at maturity, on a grid S = 60, 65, ..., 140.
// The (S, L) pairs are stored in a 2 column matrix and given to the model.
void MonteCarlo::computeLeverageMatrix() {
    int timeIndex = numSteps;
    double t = timeIndex * dt;

    vector<double> keptSpots;
    vector<double> keptLeverages;
    for (double S = 60.0; S <= 140.0; S += 5.0) {
        double condExp = computeConditionalExpectation(S, 0.5, timeIndex);
        if (condExp > 0.0) {  // skip the spots where no path was found
            keptSpots.push_back(S);
            keptLeverages.push_back(computeLeverage(t, S, condExp));
        }
    }

    int n = keptSpots.size();  // number of points we actually kept
    leverageMatrix = Matrix(n, 2);
    for (int k = 0; k < n; k++) {
        leverageMatrix.set(k, 0, keptSpots[k]);
        leverageMatrix.set(k, 1, keptLeverages[k]);
    }

    // from now on the model uses the estimated L instead of 1
    
    model.setLeverageMatrix(leverageMatrix);
}

// getters

double MonteCarlo::getInterpolatedLeverage(double t, double spot) {
    return model.getLeverage(t, spot);
}

Matrix MonteCarlo::getLeverageMatrix() const {
    return leverageMatrix;
}

LSVModel MonteCarlo::getModel() const {
    return model;
}
