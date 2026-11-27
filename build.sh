#!/usr/bin/env bash
set -e

BUILD_DIR="cmake-build-debug"

cmake -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Debug
cmake --build "$BUILD_DIR" -j"$(nproc)"
