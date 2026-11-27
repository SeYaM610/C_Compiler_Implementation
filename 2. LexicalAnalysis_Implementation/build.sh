# Just run this script

#!/bin/bash

flex 2205097.l
g++ lex.yy.c -o a.out
./a.out input.txt