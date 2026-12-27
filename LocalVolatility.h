// include guard
#ifndef LOCALVOLATILITY_H
#define LOCALVOLATILITY_H

// Using the formula given in the assignment, one can write: sigma_loc(S) = max(0.05, 0.20 + 0.0005 (100 - S)), so the vol goes up when S goes down (skew), with a floor at 5%.
// Only used in the bonus to compute the leverage. No attribute here, the formula has fixed numbers, so no constructor needed either

class LocalVolatility {
public:
    double getLocalVolatility(double spot) const;
};

#endif
