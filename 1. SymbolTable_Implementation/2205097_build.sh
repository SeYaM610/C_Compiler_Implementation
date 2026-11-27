#!/bin/bash

# Build script for the Symbol Table assignment.
# Usage: ./build.sh          (compiles to ./symtable)
# Then run with:  ./symtable <input_file> <output_file>

set -e

g++ -std=c++17 -Wall -fsanitize=address -g 2205097_main.cpp -o symtable

echo "Build successful. Run with: ./symtable <input_file> <output_file>"