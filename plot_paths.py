# Plots the paths and the leverage from the CSV files written by the C++ program.
import matplotlib.pyplot as plt
import pandas as pd

paths = pd.read_csv("paths.csv")
spot_cols = [c for c in paths.columns if c.startswith("S")]
var_cols = [c for c in paths.columns if c.startswith("V")]

fig, axes = plt.subplots(1, 2, figsize=(12, 4))
axes[0].plot(paths["t"], paths[spot_cols])
axes[0].set_title("Simulated asset paths S_t")
axes[1].plot(paths["t"], paths[var_cols])
axes[1].set_title("Simulated variance paths V_t")
for ax in axes:
    ax.set_xlabel("t")
fig.tight_layout()
fig.savefig("paths.png", dpi=150)

leverage = pd.read_csv("leverage.csv")
plt.figure(figsize=(6, 4))
plt.plot(leverage["S"], leverage["L"], "o-")
plt.axhline(1.0, color="gray", linestyle="--")
plt.title("Estimated leverage L(T, S)")
plt.xlabel("S")
plt.ylabel("L")
plt.tight_layout()
plt.savefig("leverage.png", dpi=150)
