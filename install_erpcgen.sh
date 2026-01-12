#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="./build/erpcgen"

if [ ! -d "$BUILD_DIR" ]; then
    echo "Error: directory $BUILD_DIR does not exist" >&2
    exit 1
fi

cd "$BUILD_DIR"

make install