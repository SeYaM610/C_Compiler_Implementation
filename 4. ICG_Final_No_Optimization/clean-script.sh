#!/bin/bash

# Enable extended globbing for pattern matching
shopt -s extglob

# Loop through all files that do NOT match *.sh, *.g4, *.cpp, *.h, *.hpp, *.pdf, or compile_commands.json
for file in !(*.sh|*.g4|*.cpp|*.c|*.h|*.hpp|*.pdf|compile_commands.json); do
    # Only delete if it's a regular file
    if [[ -f "$file" ]]; then
        rm -f "$file"
    fi
done

rm -rf venv
rm -rf .antlr
rm CSubsetBaseVisitor.cpp
rm CSubsetBaseVisitor.h
rm CSubsetLexer.cpp
rm CSubsetLexer.h
rm CSubsetParser.cpp
rm CSubsetParser.h
rm CSubsetVisitor.cpp
rm CSubsetVisitor.h


# Remove the 'output' directory if it exists
rm -rf output
