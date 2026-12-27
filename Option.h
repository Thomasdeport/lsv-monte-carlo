// Include guard: if this header gets included twice in the same .cpp file, the second time it will be ignored.
#ifndef OPTION_H
#define OPTION_H


// Option is the base class of the hierarchy Option -> EuropeanOption -> Call / Put.
class Option {
public:
    // constructor: called automatically when we create an option, e.g. Call c(100, 1);
    Option(double strike, double maturity);

    // destructor. It has to be virtual in the base class: we use Call and Put through an Option 
    virtual ~Option() {}

    // getters
    double getStrike() const;
    double getMaturity() const;

    // pure virtual function (the "= 0"): Option doesn't have a payoff formula, so each child class writes its own.
    virtual double payoff(double spot) const = 0;

private:
    // -> the derived classes have to go through getStrike() / getMaturity()
    double strike;
    double maturity;
};

#endif
