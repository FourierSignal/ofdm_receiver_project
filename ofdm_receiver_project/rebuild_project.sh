#!/bin/bash

# Exit on any error
set -e

# Go to project root (assuming script is run there)
BUILD_DIR="build"

echo "Cleaning build directory..."
rm -rf $BUILD_DIR

echo "Creating build directory..."
mkdir $BUILD_DIR
cd $BUILD_DIR

echo "Running cmake..."
cmake ..

echo "Building project..."
make -j$(nproc)

echo "Build complete!"

