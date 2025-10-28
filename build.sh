#!/bin/bash
# CHIP-8 Emulator Build Script for MSYS2

echo "Building CHIP-8 Emulator..."

# Create build directory
mkdir -p build
cd build

# Run CMake
cmake -G "MinGW Makefiles" ..

# Build
cmake --build .

echo ""
echo "Build complete! Run with:"
echo "  ./chip8-emulator.exe <path-to-rom>"
echo ""
echo "Or drag and drop a .ch8 file onto the window."


