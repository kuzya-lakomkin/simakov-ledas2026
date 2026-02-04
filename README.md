# ledas

Small geometry demo with a tiny helper to build and test.

Quick start

From the project root run:

```bash
./build_and_run.sh all
```

This will configure, build, run unit tests and (if successful) run the `ledas` binary.

Manual build

```bash
mkdir -p build && cd build
cmake -DCMAKE_TOOLCHAIN_FILE=../cmake/gcc-toolchain.cmake ..
cmake --build . -- -j$(nproc)
ctest --output-on-failure
./ledas
```

Prerequisites
- `cmake` and a C++ compiler (`g++`) installed.
- `git` and build tools if CMake needs to fetch GoogleTest.

Common issues
- If tests fail to download/build GoogleTest, install system tools:

```bash
sudo apt update
sudo apt install -y build-essential git cmake
```

Useful files
- `build_and_run.sh` — build/test runner
- `CMakeLists.txt` — project config (adds GoogleTest)
- `cmake/gcc-toolchain.cmake` — points CMake to `/usr/bin/g++`

That's it — run `./build_and_run.sh all` to get started.
