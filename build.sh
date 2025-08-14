#!/bin/bash

# Build script for Prime Match Protocol

set -e  # Exit on error

echo "=== Prime Match Protocol Build Script ==="

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir -p build
fi

# Navigate to build directory
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake ..

# Build the project
echo "Building project..."
make -j$(nproc)

echo ""
echo "=== Build Complete ==="
echo "Executable location: ./build/bin/prime_match_demo"
echo ""
echo "Available make targets:"
echo "  make run_demo          - Run the demo"
echo "  make run_benchmarks    - Run full benchmarks"
echo "  make run_quick_perf    - Run quick performance test"
echo "  make run_perf_100      - Run performance test for 100 symbols"
echo "  make run_perf_10k      - Run performance test for 10000 symbols"
echo ""
echo "Direct usage examples:"
echo "  ./build/bin/prime_match_demo --test --basic-comparison"
echo "  ./build/bin/prime_match_demo --benchmark"
echo "  ./build/bin/prime_match_demo --perf-quick"