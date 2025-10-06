#!/bin/bash

echo "Cleaning build artifacts..."

# Remove build directory and all its contents
if [ -d "build" ]; then
    rm -rf build
    echo "Build directory removed."
else
    echo "Build directory does not exist."
fi

# Remove any old executables in root directory (from previous builds)
if [ -f "pizza_system.exe" ]; then
    rm pizza_system.exe
    echo "Removed old pizza_system.exe"
fi

if [ -f "pizza_system_gui.exe" ]; then
    rm pizza_system_gui.exe
    echo "Removed old pizza_system_gui.exe"
fi

if [ -f "pizza_system" ]; then
    rm pizza_system
    echo "Removed old pizza_system"
fi

if [ -f "pizza_system_gui" ]; then
    rm pizza_system_gui
    echo "Removed old pizza_system_gui"
fi

# Remove old obj directory if it exists
if [ -d "obj" ]; then
    rm -rf obj
    echo "Removed old obj directory."
fi

echo "Clean complete!"