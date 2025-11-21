#!/bin/bash
if [ -d "build" ]; then
    ./build/lab5_app
else
    echo "Build directory not found. Run build_and_test.sh first."
fi