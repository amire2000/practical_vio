# Week 7 — Evaluation and debugging
## Module 13 — Measure estimation accuracy
Your main evaluation metric will be horizontal vector RMSE.

$$
RMSE_{xy}=
\sqrt{
\frac{1}{N}
\sum_{i=1}^{N}
\left(
e_{x,i}^{2}+e_{y,i}^{2}
\right)
}
$$


Where:

$$
e_x=v_{x,estimated}-v_{x,reference}
$$

You will generate:

- Estimated versus reference velocity plots.
- Velocity error plots.
- Horizontal speed plots.
- Initialization-time plots.
- Feature-count plots.
- Processing-time distributions.
Pay particular attention to coordinate alignment and timestamp synchronization.

---

## Module 14 — Controlled failure experiments

| Experiment | What you learn |
|---|---|
| Reduce IMU frequency from 100 to 50 Hz | Sensitivity to IMU sampling |
| Add a 10 ms timestamp offset | Camera–IMU synchronization |
| Reduce feature count | Accuracy versus computation |
| Introduce calibration errors | Extrinsic sensitivity |
| Examine low-texture scenes | Visual tracking limitations |
| Examine rapid rotation | Tracking and propagation behavior |
| Compare different startup intervals | Initialization reliability |

The 50 Hz experiment is especially relevant to your previous experience with Betaflight IMU streaming limitations.

