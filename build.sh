#!/bin/bash

# Build script for ENGINE_3D

set -e

echo "Building ENGINE_3D..."

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    mkdir build
fi

cd build

# Configure with CMake
cmake ..

# Build
make -j$(nproc)

echo "Build complete! Binary at: build/ENGINE_3D"
