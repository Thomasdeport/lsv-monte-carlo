# LSV Monte Carlo pricer

This project prices a European Call and Put with a local-stochastic volatility model, using Monte Carlo. The variance follows a Heston model. In the main part the leverage L is equal to 1, and in the bonus it is estimated from the simulated paths.

To compile and run:

    clang++ -std=c++17 -O2 *.cpp -o lsv
    ./lsv

The parameters are in input.txt. You can change the values without recompiling, but keep the lines in the same order. The prices are written in output.txt.

To draw the plots after a run (needs pandas and matplotlib):

    python3 plot_paths.py

Each class has its own .h and .cpp file. The best place to start reading is main.cpp, then MonteCarlo.cpp, where the simulation is done. The class diagram is in uml_class_diagram.png.

heston_reference.py is not part of the C++ project. It computes the Heston price with a formula, to check the Monte Carlo prices when L = 1.
