#!/bin/sh
set -e
mkdir -p build
F="-std=c++17 -O2 -Wall -static -DUNICODE -D_UNICODE"
x86_64-w64-mingw32-g++ $F src/main.cpp -o build/UltimatePCOptimizer.exe -municode -mwindows -lpsapi -ladvapi32 -s
x86_64-w64-mingw32-g++ $F src/test.cpp -o build/tests.exe -lpsapi -ladvapi32 -s
