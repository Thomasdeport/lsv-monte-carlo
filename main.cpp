
// main.cpp includes the .h files. The .cpp of each class are compiled separately and linked with main.

#include "Call.h"
#include "HestonModel.h"
#include "LSVModel.h"
#include "LocalVolatility.h"
#include "Matrix.h"
#include "MonteCarlo.h"
#include "Put.h"


#include <fstream>   // read input.txt and write output.txt
#include <iomanip>   
#include <iostream> 
#include <string>

using namespace std;

// Parameters of the assignment. I declare them here (global variables) so that
// buildModel and savePaths can use them too. They get their values from input.txt.
double S0, K, r, q, T, V0, theta, kappa, xi, rho;
int numSimulations, numSteps;


/*
input.txt has one parameter per line: a name then its value, always in the same order.
"in >> name >> S0" reads the first word into name (only there so the file is readable)
and the number into S0, exactly like cin >> but from a file.
Returns false if the file can't be opened, so main can stop.
*/ 
bool readInputs(const string& fileName) {
    ifstream in(fileName);
    if (!in) {  // the stream is "false" if the file couldn't be opened
        cout << "Could not open " << fileName << endl;
        return false;
    }
    string name;
    in >> name >> S0;
    in >> name >> K;
    in >> name >> r;
    in >> name >> q;
    in >> name >> T;
    in >> name >> V0;
    in >> name >> theta;
    in >> name >> kappa;
    in >> name >> xi;
    in >> name >> rho;
    in >> name >> numSimulations;
    in >> name >> numSteps;
    return true;
}

// small helper so we can rebuild the model with another rho (study of rho)
LSVModel buildModel(double correlation) {
    HestonModel heston(kappa, theta, xi, correlation, V0);
    LocalVolatility localVol;
    return LSVModel(S0, r, q, heston, localVol);
}

/*
used to write the first paths in a csv file, plot_paths.py then draws them.
mc is passed by const reference: no copy of all the paths, and we only read them.
*/ 
void savePaths(const MonteCarlo& mc, int numPaths) {
    ofstream file("paths.csv");
    file << "t";
    for (int i = 0; i < numPaths; i++) file << ",S" << i;
    for (int i = 0; i < numPaths; i++) file << ",V" << i;
    file << "\n";
    for (int n = 0; n <= numSteps; n++) {
        file << n * T / numSteps;
        for (int i = 0; i < numPaths; i++) file << "," << mc.getSpot(i, n);
        for (int i = 0; i < numPaths; i++) file << "," << mc.getVariance(i, n);
        file << "\n";
    }
}

int main() {
    if (!readInputs("input.txt")) {
        return 1;
    }

    // all the results go into output.txt.
    ofstream out("output.txt");
    out << fixed << setprecision(4);

    // creating the options by calling the constructors Call(K, T) and Put(K, T)
    Call call(K, T);
    Put put(K, T);

    // 1) prices with L = 1
    out << "=== Prices with L(t,S) = 1 ===" << endl;
    MonteCarlo mc(numSimulations, numSteps, T, buildModel(rho));
    mc.simulatePaths();
    out << "Call: " << mc.priceOption(call) << endl;
    out << "Put:  " << mc.priceOption(put) << endl;
    savePaths(mc, 10); // limit fixed to 10 for clarity
    out << "(10 paths of S and V saved to paths.csv)" << endl;

    // 2) same prices for several values of rho
    out << "\n=== Effect of rho ===" << endl;
    out << "  rho      Call       Put" << endl;
    double rhoValues[5] = {-0.9, -0.5, 0.0, 0.5, 0.9};
    for (int k = 0; k < 5; k++) {
        MonteCarlo mcRho(numSimulations, numSteps, T, buildModel(rhoValues[k]));
        mcRho.simulatePaths();
        out << setw(5) << setprecision(1) << rhoValues[k] << setprecision(4)
             << setw(10) << mcRho.priceOption(call) << setw(10) << mcRho.priceOption(put) << endl;
    }

    // 3) same prices for several numbers of simulations
    out << "\n=== Effect of the number of simulations ===" << endl;
    out << "      N      Call       Put" << endl;
    int nValues[5] = {1000, 5000, 10000, 20000, 50000};
    for (int k = 0; k < 5; k++) {
        MonteCarlo mcN(nValues[k], numSteps, T, buildModel(rho));
        mcN.simulatePaths();
        out << setw(7) << nValues[k] << setw(10) << mcN.priceOption(call)
             << setw(10) << mcN.priceOption(put) << endl;
    }

    // 4) bonus: estimate L from the paths of mc, then simulate again with it
    out << "\n=== Bonus: leverage matrix (S, L) at t = T ===" << endl;
    mc.computeLeverageMatrix();
    Matrix leverage = mc.getLeverageMatrix();
    cout << "Leverage matrix (S, L):" << endl;
    leverage.display();  // display() prints on the screen
    for (int k = 0; k < leverage.getRows(); k++) {
        out << setw(12) << leverage.get(k, 0) << setw(12) << leverage.get(k, 1) << endl;
    }

    ofstream levFile("leverage.csv");
    levFile << "S,L\n";
    for (int k = 0; k < leverage.getRows(); k++) {
        levFile << leverage.get(k, 0) << "," << leverage.get(k, 1) << "\n";
    }

    out << "Interpolated L at S = 97.5: " << mc.getInterpolatedLeverage(T, 97.5) << endl;

    // mc.getModel() now contains the estimated L.
    // same seed as before, so the difference with L = 1 really comes from the leverage
    MonteCarlo mcLeverage(numSimulations, numSteps, T, mc.getModel());
    mcLeverage.simulatePaths();

    out << "\nPrice comparison:" << endl;
    out << "                L = 1 Estimated L" << endl;
    out << "Call     " << setw(12) << mc.priceOption(call) << setw(12) << mcLeverage.priceOption(call) << endl;
    out << "Put      " << setw(12) << mc.priceOption(put) << setw(12) << mcLeverage.priceOption(put) << endl;

    out.close();  // not strictly needed (done automatically at the end), but cleaner
    cout << "Done, results written to output.txt" << endl;
    return 0;
}
