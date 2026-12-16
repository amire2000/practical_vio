"""Align and compare OpenVINS estimates against available TUM VI motion capture."""

import argparse

import matplotlib.pyplot as plt
import numpy as np


def read_samples(path, columns):
    # Read timestamps as integers to retain nanosecond precision.
    stamps = np.loadtxt(path, delimiter=",", comments="#", usecols=(0,),
                        dtype=np.int64, ndmin=1, skiprows=1)
    values = np.loadtxt(path, delimiter=",", comments="#",
                        usecols=range(1, columns + 1), ndmin=2, skiprows=1)
    if len(stamps) < 2 or np.any(np.diff(stamps) <= 0) or not np.isfinite(values).all():
        raise ValueError(f"{path}: expected finite samples with increasing timestamps")
    return stamps, values


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("estimate")
    parser.add_argument("mocap")
    parser.add_argument("--align-seconds", type=float, default=3.0)
    parser.add_argument("--gap-seconds", type=float, default=0.1)
    parser.add_argument("--csv", default="tumvi-comparison.csv")
    args = parser.parse_args()
    if args.align_seconds <= 0 or args.gap_seconds <= 0:
        parser.error("Durations must be positive")

    est_ns, est = read_samples(args.estimate, 6)
    gt_ns, gt = read_samples(args.mocap, 3)
    t = (est_ns - est_ns[0]) * 1e-9
    gt_t = (gt_ns - est_ns[0]) * 1e-9
    reference = np.full_like(est, np.nan)
    segment = np.full(len(t), -1)
    splits = np.flatnonzero(np.diff(gt_t) > args.gap_seconds) + 1
    for index, samples in enumerate(np.split(np.arange(len(gt_t)), splits)):
        if len(samples) < 3:
            continue
        ts = gt_t[samples]
        p = gt[samples]
        v = np.gradient(p, ts, axis=0, edge_order=2)
        mask = (t >= ts[1]) & (t <= ts[-2])
        for col, values in enumerate(np.column_stack((p, v)).T):
            reference[mask, col] = np.interp(t[mask], ts, values)
        segment[mask] = index

    valid = segment >= 0
    # Require overlap with the first mocap segment. Aligning at the end hides drift.
    start = np.flatnonzero(segment == 0)
    if not len(start):
        parser.error("No estimate overlaps the initial mocap segment. Plot the estimate alone or use a room sequence.")
    align = (segment == 0) & (t <= t[start[0]] + args.align_seconds)
    if align.sum() < 3:
        parser.error("Need at least three paired samples in the alignment interval")

    # Both frames are gravity-aligned. Fit a single yaw and a translation.
    p = est[align, :3]
    q = reference[align, :3]
    x = p[:, :2] - p[:, :2].mean(axis=0)
    y = q[:, :2] - q[:, :2].mean(axis=0)
    if min(np.linalg.norm(np.ptp(x, axis=0)), np.linalg.norm(np.ptp(y, axis=0))) < 0.15:
        parser.error("Too little horizontal motion to fit heading. Increase --align-seconds if the first segment permits.")
    cross = np.sum(x[:, 0] * y[:, 1] - x[:, 1] * y[:, 0])
    dot = np.sum(x * y)
    yaw = np.arctan2(cross, dot)
    c, s = np.cos(yaw), np.sin(yaw)
    rotation = np.array([[c, -s, 0], [s, c, 0], [0, 0, 1]])
    translation = q.mean(axis=0) - rotation @ p.mean(axis=0)
    aligned = np.column_stack((est[:, :3] @ rotation.T + translation,
                               est[:, 3:] @ rotation.T))
    scored = valid & ~align
    if scored.any():
        rmse = np.sqrt(np.mean((aligned[scored] - reference[scored]) ** 2, axis=0))
        print("Position RMSE XYZ [m]:", rmse[:3])
        print("Velocity RMSE XYZ [m/s], differentiated mocap:", rmse[3:])
    else:
        print("No reference samples remain outside the alignment interval")
    print(f"Aligned on {align.sum()} samples. Scored {scored.sum()} of {len(t)} estimates.")

    import csv
    names = ("px", "py", "pz", "vx", "vy", "vz")
    with open(args.csv, "w", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(["timestamp_ns", "elapsed_s", "mocap_segment", "scored",
                         *[f"est_{x}" for x in names], *[f"gt_{x}" for x in names]])
        for i, stamp in enumerate(est_ns):
            truth = reference[i].tolist() if valid[i] else [""] * 6
            writer.writerow([stamp, t[i], segment[i] if valid[i] else "",
                             int(scored[i]), *aligned[i], *truth])

    fig, axes = plt.subplots(2, 3, sharex=True, figsize=(12, 6), layout="constrained")
    for i, ax in enumerate(axes.flat):
        ax.plot(t, aligned[:, i], label="OpenVINS")
        for j in np.unique(segment[valid]):
            mask = segment == j
            ax.plot(t[mask], reference[mask, i], "--", color="tab:orange",
                    label="Mocap" if j == 0 else None)
        ax.axvspan(t[start[0]], t[align][-1], alpha=0.12, color="gray")
        ax.set_title(names[i])
        ax.set_ylabel("m" if i < 3 else "m/s")
        ax.grid(alpha=0.25)
    axes[0, 0].legend()
    for ax in axes[1]:
        ax.set_xlabel("Elapsed time [s]")
    plt.show()


if __name__ == "__main__":
    main()
