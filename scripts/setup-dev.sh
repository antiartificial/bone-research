#!/bin/bash

# Development setup script for Services Preflet

echo "Setting up Services Preflet development environment..."

# Check for required dependencies
check_dependency() {
    if ! command -v $1 &> /dev/null; then
        echo "Error: $1 is not installed"
        exit 1
    fi
}

echo "Checking dependencies..."
check_dependency "cmake"
check_dependency "pkg-config"

# Check for Qt6
if ! pkg-config --exists Qt6Core; then
    echo "Warning: Qt6 not found. Please install Qt6 development packages."
fi

# Check for systemd development files
if ! pkg-config --exists libsystemd; then
    echo "Warning: libsystemd development files not found."
fi

# Create build directory
mkdir -p build

echo "Development environment setup complete!"
echo "Next steps:"
echo "1. Install Qt6 development packages if not already installed"
echo "2. Install systemd development packages"
echo "3. Run 'cmake -B build' to configure the build"
echo "4. Run 'cmake --build build' to compile"