// include guard
#ifndef HESTONMODEL_H
#define HESTONMODEL_H

// Heston model for the variance:
// dV_t = kappa (theta - V_t) dt + xi sqrt(V_t) dW_t^V
class HestonModel {
public:
    HestonModel(double kappa, double theta, double xi, double rho, double initialVariance);

    // one step of the Euler scheme (formula in the .cpp)
    double evolveVariance(double variance, double ZV, double dt);

    double getInitialVariance() const;
    double getRho() const;

private:
    double kappa;  // speed of mean reversion
    double theta;  // long run variance 
    double xi;     // VolVar
    double rho;    // correlation between BM
    double initialVariance;  // V_0
};

#endif
