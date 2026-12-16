# QtVisionInspector

A Qt 6 + OpenCV desktop demo that inspects fruit on a conveyor for internal browning, live, and shows the operator which fruit pass and which fail.

**All scan data is simulated.** A normal camera cannot see inside fruit, so the demo generates scans at two wavelengths (730 nm and 800 nm), inspired by published dual-laser research. The focus is the software around the sensor: acquisition, real-time processing and the operator UI. The results say nothing about accuracy on real fruit.

## Architecture

![System overview](docs/architecture.png)

| Layer | Responsibility |
|---|---|
| **Acquisition** | Reads frames on a background thread |
| **Inspection** | Finds each fruit, measures browning, decides pass or fail |
| **Operator UI** | Shows the live result and lets the operator start, stop and tune the sensitivity |

## Design ideas

- **Each layer does one job.** With a real scanner, most of the change would be in acquisition, plus recalibrating the inspection.
- **The UI does not wait for the data source.** Frames are read on a separate thread and reach the UI through Qt queued signals, so frame data needs no lock.
- **Compare two wavelengths instead of using one.** Browning darkens 730 nm much more than 800 nm in the simulated data. The 730/800 ratio cancels brightness differences between fruit, so one threshold works for all of them.
- **The operator stays in the loop.** A new sensitivity applies from the next frame and is remembered after a restart.
- **The window contains no logic.** `InspectionController` holds the state and runs the inspection; the window only shows it and forwards clicks.
- **Readable at a glance.** Results are large and use a symbol and a word as well as colour. Errors appear in the window, not only in the terminal.

## How the inspection works

1. Find the fruit in the 800 nm image, which browning barely affects.
2. Compute the 730/800 ratio. Low values mean browning.
3. Fail a fruit if browning covers more than 3% of its area.

## Limitations

- Touching fruit are detected as one.
- Counts are for the current frame, not a running total.
- Inspection runs on the UI thread. It is fast enough now, but a heavier algorithm should move to a worker thread.
- Thresholds are tuned for simulated data. Real use needs calibration on fruit that has been cut open and checked.

## Build and run

On Ubuntu 24.04:

    sudo apt install g++ cmake ninja-build qt6-base-dev libopencv-dev libgl1-mesa-dev
    cmake -S . -B build -G Ninja
    cmake --build build
    mkdir -p samples
    ./build/make_scan samples/scan.avi
    ./build/viewer

`make_scan` generates the simulated scan (about 60 MB). The viewer plays it by default; pass a path to play another file.

## Tests

    ctest --test-dir build --output-on-failure

The tests check the pass/fail decision on healthy fruit, fruit with browning and an empty belt. GitHub Actions builds the project and runs them on every push.

## Logs

The viewer logs starts, stops, errors and sensitivity changes. On Linux the file is `~/.local/share/QtVisionInspector/viewer.log`. At startup, a file over 1 MB is moved to `viewer.log.1`.
