# Download and check Mid-Air

Use the **Kite training environment**, **Sunny** weather and **trajectory
0000** as the course development flight. Keep the dataset on the host so Python
can inspect it directly and Docker can mount the same files. Run the commands
below from the repository root in Bash. You need `wget`, `unzip` and `uv` on
the host.

## Request the download list

1. On the official download page, select **Left RGB** and **Down RGB** under
   Image Type.
2. Under Train Data, open **Select individual trajectories** for **Kite**.
   Clear any preselected weather and trajectory choices, then select the
   **Sunny** entry for **0000** only. Leave benchmark checkboxes clear.
3. Submit the form. The site currently asks for an academic or company email,
   acceptance of the dataset terms, and a CAPTCHA. Save the resulting
   `download_config.txt`. The list includes the HDF5 records for the selected
   weather, which can contain trajectory groups beyond the images you selected.

[Official Mid-Air download page](https://midair.ulg.ac.be/download.html)

## Download and extract on the host

Set `download_list` to the actual location of the file from the browser.
`wget` preserves the archive directory hierarchy. The official download
layout starts with `MidAir/` inside your chosen dataset directory.

```bash
download_list="$HOME/Downloads/download_config.txt"
dataset_dir="$PWD/data/midair"

mkdir -p "$dataset_dir"
(
  cd "$dataset_dir" &&
  wget --content-disposition -x -nH -i "$download_list"
)
```

Test each ZIP and extract it alongside the archive. `unzip -n` preserves files
that are already present. If a ZIP fails its integrity check, obtain a fresh
copy of that archive before continuing.

```bash
(
  set -e
  while IFS= read -r -d '' archive; do
    unzip -tq "$archive"
    unzip -nq "$archive" -d "$(dirname "$archive")"
  done < <(find "$dataset_dir" -type f -name '*.zip' -print0)
)

find "$dataset_dir" -type f -name sensor_records.hdf5 -print
```

Use the HDF5 file for Kite training and Sunny in the next step. The
`color_left/trajectory_0000/` and `color_down/trajectory_0000/` image
directories should sit beside that HDF5 file. HDF5 image paths are relative
to its parent directory, so preserve their layout. [Mid-Air file organization](https://midair.ulg.ac.be/data_organization.html)

## Verify the development flight

If `find` printed a different path for the Kite Sunny HDF5 file, use that
path for `records`. This check reads the selected trajectory, checks that
every listed image exists, and decodes sample images from each view.
`uv run --with` supplies the inspection dependencies for this invocation.

```bash
records="$dataset_dir/MidAir/Kite_training/sunny/sensor_records.hdf5"

uv run --with h5py --with pillow python - "$records" <<'PY'
from pathlib import Path
import sys

import h5py
import numpy as np
from PIL import Image

records = Path(sys.argv[1])
with h5py.File(records, "r") as hdf5:
    flight = hdf5["trajectory_0000"]
    frame_counts = []
    for camera in ("color_left", "color_down"):
        paths = [records.parent / name for name in flight[f"camera_data/{camera}"].asstr()[:]]
        if len(paths) <= 10:
            raise SystemExit(f"{camera}: too few frames for the timing check")
        for path in paths:
            if not path.is_file():
                raise SystemExit(f"Missing {camera} image: {path}")
        for path in (paths[0], paths[len(paths) // 2], paths[-1]):
            with Image.open(path) as image:
                image.load()
                print(f"{camera}: {image.width} x {image.height} at {path}")
        frame_counts.append(len(paths))
        print(f"{camera}: {len(paths)} frames")

    if frame_counts[0] != frame_counts[1]:
        raise SystemExit("The two camera streams have different frame counts")

    sample_counts = {}
    for name in ("imu/accelerometer", "imu/gyroscope", "groundtruth/velocity"):
        samples = flight[name][:]
        if samples.ndim != 2 or samples.shape[1] != 3 or len(samples) <= 40:
            raise SystemExit(f"{name}: expected at least 41 samples with 3 columns")
        if not np.isfinite(samples).all():
            raise SystemExit(f"{name}: found non-finite values")
        sample_counts[name] = len(samples)
        print(f"{name}: {samples.shape}, {samples.dtype}")

    accel_count = sample_counts["imu/accelerometer"]
    if accel_count != sample_counts["imu/gyroscope"]:
        raise SystemExit("Accelerometer and gyroscope sample counts differ")
    last_frame_time = (frame_counts[0] - 1) / 25
    for name, count in sample_counts.items():
        if (count - 1) / 100 < last_frame_time:
            print(f"Check stream endpoint: {name} ends before the final camera frame")

    print(f"Frame 10 at {10 / 25:.3f} s matches IMU sample 40 at {40 / 100:.3f} s")
PY
```

The timing check uses Mid-Air's documented zero-based indexing and nominal
rates of **25 Hz** for camera frames and **100 Hz** for IMU and reference
velocity. The printed timestamps show the expected correspondence from the
indices. Investigate any endpoint message when choosing the replay window.
[Mid-Air file organization](https://midair.ulg.ac.be/data_organization.html)

## Check Docker can read the same files

With the [OpenVINS image built](openvins-docker.md), use the absolute paths in
`dataset_dir` and `records` from the previous steps. The container checks
that the HDF5 file is readable through the read-only mount.

```bash
records_relative="${records#"$dataset_dir"/}"

docker run --rm --network none --user "$(id -u):$(id -g)" \
  --mount "type=bind,src=$dataset_dir,dst=/data/midair,readonly" \
  practical-vio-openvins:6948812 \
  sh -ec 'test -r "$1" && ls -lh "$1"' sh "/data/midair/$records_relative"
```

## Use the prepared data in the course

Start with the [Week 1 inspection](syllabus.md#2-inspect-mid-air). Use the
camera paths and measured accelerometer and gyroscope streams for the later
[Week 6 replay](syllabus.md#week-6). Run each camera mount separately with the
same measured IMU stream. Keep `groundtruth/velocity` for the
[evaluation protocol](roadmap.md#comparison-protocol).
