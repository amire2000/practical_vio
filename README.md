# practical_vio

A MkDocs Material learning site for visual-inertial odometry (VIO) with OpenVINS
and the Mid-Air dataset.

Hands-on course for estimating drone velocity from one camera and a six-axis IMU.
See the [course About page](docs/about.md) for the learning goals and progression.

- [Roadmap](docs/roadmap.md) — milestones and the capstone protocol
- [Syllabus](docs/syllabus.md) — eight weeks of planned sessions and exercises

## Preview locally

Run the preview from this directory with Python 3.11 or newer and uv installed.

```bash
uv run --locked mkdocs serve
```

Open http://127.0.0.1:8000/. This command builds the static site into `site/`.

```bash
uv run --locked mkdocs build --strict
```
