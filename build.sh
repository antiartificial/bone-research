#!/bin/bash

# Build script for BONE Services Preflet
# Supports both Haiku and VitruvianOS builds

set -e

BUILD_TYPE=${1:-Debug}
BUILD_DIR="build-${BUILD_TYPE,,}"

echo "Building BONE Services Preflet (${BUILD_TYPE} build)..."

# Create build directory
mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

# Detect platform
if [ "$(uname)" = "Haiku" ]; then
    echo "Building for Haiku..."
    cmake .. -DCMAKE_BUILD_TYPE="${BUILD_TYPE}" -DHAIKU=ON
else
    echo "Building for VitruvianOS/Linux..."
    cmake .. -DCMAKE_BUILD_TYPE="${BUILD_TYPE}"
fi

# Build
make -j$(nproc 2>/dev/null || echo 4)

echo "Build complete! Binary: ${BUILD_DIR}/ServicesPreflet"

# Optional: Install if requested
if [ "$2" = "install" ]; then
    echo "Installing..."
    sudo make install
    echo "Installation complete!"
fi
