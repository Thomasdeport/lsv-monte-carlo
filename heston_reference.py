# Semi-analytic Heston prices (Fourier inversion), used as a reference for the Monte Carlo with L = 1 in the report.
import numpy as np

S0, K, r, T = 100.0, 100.0, 0.03, 1.0  # q = 0
V0, theta, kappa, xi = 0.04, 0.04, 2.0, 0.20


def char_function(u, rho):
    """E[exp(i u ln S_T)] in the Heston model."""
    b = kappa - rho * xi * 1j * u
    d = np.sqrt(b**2 + xi**2 * (1j * u + u**2))
    g = (b - d) / (b + d)
    e = np.exp(-d * T)
    C = kappa * theta / xi**2 * ((b - d) * T - 2 * np.log((1 - g * e) / (1 - g)))
    D = (b - d) / xi**2 * (1 - e) / (1 - g * e)
    return np.exp(1j * u * (np.log(S0) + r * T) + C + D * V0)


def integrate(y, x):
    return np.sum((y[1:] + y[:-1]) / 2 * np.diff(x))


def heston_prices(rho):
    u = np.linspace(1e-6, 200, 200_001)
    k = np.exp(-1j * u * np.log(K)) / (1j * u)
    P1 = 0.5 + integrate((k * char_function(u - 1j, rho)).real, u) / (np.pi * S0 * np.exp(r * T))
    P2 = 0.5 + integrate((k * char_function(u, rho)).real, u) / np.pi
    call = S0 * P1 - K * np.exp(-r * T) * P2
    return call, call - S0 + K * np.exp(-r * T)


for rho in (-0.9, -0.5, 0.0, 0.5, 0.9):
    call, put = heston_prices(rho)
    print(f"rho = {rho:4.1f}   Call = {call:.4f}   Put = {put:.4f}")
