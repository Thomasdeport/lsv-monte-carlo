# Summary

With the parameters of the assignment (rho = -0.5, 10,000 paths, 252 steps), the prices are:

- L = 1: Call 9.3630, Put 6.3286
- estimated L: Call 9.4673, Put 6.4362

When L = 1 the model is just Heston, and the Heston formula gives 9.345 for the Call and 6.389 for the Put. The Monte Carlo prices are close to these values.

Changing rho does not move the prices much, because the strike is at the money. The Call goes from 9.37 (rho = -0.9) to 9.20 (rho = 0.9).

With more simulations the prices get closer to the formula, but not at every step, since the error is random. It decreases like 1/sqrt(N).

For the bonus, L is about 0.86 for S = 60 and 1.05 for S = 140. With a negative rho, the Heston variance is already high when the spot is low, so L has to reduce it there.

The main limit is that L is estimated only at maturity and then used at every date. It would be better to estimate it at several dates. The seed is fixed, so the results are the same at each run on the same computer.

More details and the plots are in the report.
