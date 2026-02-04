#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="$ROOT_DIR/build"
TOOLCHAIN="$ROOT_DIR/cmake/gcc-toolchain.cmake"

usage() {
  echo "Usage: $0 [all|configure|build|test|run|clean]"
  exit 1
}

action=${1:-all}

case "$action" in
  all)
    rm -rf "$BUILD_DIR"
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    cmake -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN" ..
    cmake --build . -- -j$(nproc)
    cmake --build . --target run_tests || true
    if [ -x "./ledas" ]; then
      ./ledas
    else
      echo "Executable not found: $BUILD_DIR/ledas"
    fi
    ;;

  configure)
    rm -rf "$BUILD_DIR"
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    cmake -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN" ..
    ;;

  build)
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    cmake --build . -- -j$(nproc)
    ;;

  test)
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    ctest --output-on-failure
    ;;

  run)
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    ./ledas
    ;;

  clean)
    if [ -d "$BUILD_DIR" ]; then
      # If configured, try to run CMake's clean target first (preserves cache if desired)
      if [ -f "$BUILD_DIR/CMakeCache.txt" ]; then
        (cd "$BUILD_DIR" && cmake --build . --target clean) || true
      fi
      rm -rf "$BUILD_DIR"
      echo "Cleaned $BUILD_DIR"
    else
      echo "Nothing to clean. $BUILD_DIR does not exist."
    fi
    ;;

  *)
    usage
    ;;
esac
