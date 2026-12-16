import sys

import matplotlib.pyplot as plt
import numpy as np

data = np.loadtxt(sys.argv[1], delimiter=",", skiprows=1, ndmin=2)
if data.size == 0:
    raise SystemExit("The CSV has no data rows. Check the simulator log.")

time = data[:, 0] - data[0, 0]
estimate = data[:, 1:7]
truth = data[:, 7:13]

fig, axes = plt.subplots(2, 3, figsize=(12, 6), sharex=True,
                         layout="constrained")

for i, ax in enumerate(axes.flat):
    quantity, unit = ("Position", "m") if i < 3 else ("Velocity", "m/s")
    rmse = np.sqrt(np.mean((estimate[:, i] - truth[:, i]) ** 2))
    ax.plot(time, estimate[:, i], label="OpenVINS")
    ax.plot(time, truth[:, i], "--", label="Ground truth")
    ax.set_title(f"{quantity} {'XYZ'[i % 3]} · RMSE {rmse:.3f} {unit}")
    ax.grid(alpha=0.3)

axes[0, 0].legend()
for ax in axes[1]:
    ax.set_xlabel("Elapsed time [s]")

plt.show()