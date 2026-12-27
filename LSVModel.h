// include guard
#ifndef LSVMODEL_H
#define LSVMODEL_H

#include "HestonModel.h"
#include "LocalVolatility.h"
#include "Matrix.h"

// LSV model for the spot:
// dS_t / S_t = (r - q) dt + L(t, S_t) sqrt(V_t) dW_t^S
// The variance V comes from the Heston model.
// In the main part L = 1, in the bonus L is read from the (S, L) table we estimated.


// Here a class contains objects of other classes as attributes
// (a HestonModel, a LocalVolatility and a Matrix): this is composition.
class LSVModel {
public:
    LSVModel(double initialSpot, double r, double q, HestonModel heston, LocalVolatility localVol);

    double getLeverage(double t, double spot) const;
    double evolveSpot(double spot, double variance, double ZS, double dt, double t);

    // bonus: we give the estimated (S, L) table to the model
    void setLeverageMatrix(Matrix matrix);

    HestonModel getHeston() const;
    LocalVolatility getLocalVol() const;
    double getInitialSpot() const;
    double getRate() const;

private:
    double initialSpot;  // S_0
    double r;            // risk free rate
    double q;            // dividend yield
    HestonModel heston;
    LocalVolatility localVol;

    bool useEstimatedLeverage;  // false until the bonus is run, then getLeverage stops returning 1
    Matrix leverageMatrix;      // column 0 = S, column 1 = L
};

#endif
