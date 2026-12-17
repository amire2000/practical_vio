"""Compare the same velocities in body and world axes during a yaw turn."""

from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np


def rotate_xyzw(quaternion, vector):
    """Apply a unit Hamilton quaternion stored as (x, y, z, w)."""
    axis_part = quaternion[:3]
    twice_cross = 2 * np.cross(axis_part, vector)
    return vector + quaternion[3] * twice_cross + np.cross(axis_part, twice_cross)


def main():
    """Check a 90-degree rotation and plot both velocity scenarios."""
    yaw_degrees = np.linspace(0, 90, 91)
    yaw = np.deg2rad(yaw_degrees)
    cosine, sine = np.cos(yaw), np.sin(yaw)
    zero, one = np.zeros_like(yaw), np.ones_like(yaw)
    world_from_body = np.stack(
        [
            np.stack([cosine, -sine, zero], axis=-1),
            np.stack([sine, cosine, zero], axis=-1),
            np.stack([zero, zero, one], axis=-1),
        ],
        axis=-2,
    )
    forward_body = np.array([3.0, 0.0, 0.0])
    fixed_world = np.array([3.0, 0.0, 0.0])
    forward_world = world_from_body @ forward_body
    fixed_body = world_from_body.transpose(0, 2, 1) @ fixed_world

    quarter_turn = world_from_body[-1]
    q_xyzw = np.array([0.0, 0.0, np.sin(yaw[-1] / 2), np.cos(yaw[-1] / 2)])
    np.testing.assert_allclose(quarter_turn.T @ quarter_turn, np.eye(3), atol=1e-12)
    np.testing.assert_allclose(np.linalg.det(quarter_turn), 1)
    np.testing.assert_allclose(forward_world[-1], [0, 3, 0], atol=1e-12)
    np.testing.assert_allclose(fixed_body[-1], [0, -3, 0], atol=1e-12)
    for basis_vector in np.eye(3):
        rotated = quarter_turn @ basis_vector
        np.testing.assert_allclose(rotate_xyzw(q_xyzw, basis_vector), rotated, atol=1e-12)
        np.testing.assert_allclose(rotate_xyzw(-q_xyzw, basis_vector), rotated, atol=1e-12)

    fig, axes = plt.subplots(2, 2, sharex=True, sharey=True, layout="constrained")
    for ax, velocity, title in zip(
        axes.flat,
        [np.tile(forward_body, (yaw.size, 1)), forward_world,
         np.tile(fixed_world, (yaw.size, 1)), fixed_body],
        ["Nose-following • body", "Nose-following • world",
         "Fixed direction • world", "Fixed direction • body"],
    ):
        ax.plot(yaw_degrees, velocity[:, 0], label="x", color="#075985")
        ax.plot(yaw_degrees, velocity[:, 1], "--", label="y", color="#a03a13")
        ax.set_title(title)
        ax.grid(alpha=0.25)
    axes[0, 0].legend()
    fig.supxlabel("Yaw (degrees)")
    fig.supylabel("Velocity component (m/s)")
    output = Path("outputs/week2/coordinate-frames.png")
    output.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(output, dpi=160)
    print(f"Rotation checks passed. Plot saved to {output}")


if __name__ == "__main__":
    main()
