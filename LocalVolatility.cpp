#include "LocalVolatility.h"

#include <algorithm>  

using namespace std;

double LocalVolatility::getLocalVolatility(double spot) const {
    // using the assignment's formula: sigma_loc(S) = 0.2 + 0.0005 * (100 - S), but truncated at 0.05.
    return max(0.05, 0.20 + 0.0005 * (100.0 - spot));
}
