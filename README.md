# qt-camera-viewer

Small Qt 6 Widgets app: a worker thread produces **simulated** camera frames and the UI thread displays them.
It is a learning project to show the threading and signal/slot pattern I used on a real industrial camera host app. It is not production code and does not contain any employer code.

- Qt 6 (Widgets, Test), C++17, CMake
- `FrameSource` runs in a `QThread`; frames reach the UI through a queued signal
- Qt Test + GitHub Actions (offscreen platform)

Core code written by me; Claude Code was used for the build/CI scaffolding and for review and explanation of Qt concepts.

## Build

    sudo apt install qt6-base-dev cmake ninja-build
    cmake -S . -B build -G Ninja && cmake --build build
    ctest --test-dir build --output-on-failure
    ./build/viewer
