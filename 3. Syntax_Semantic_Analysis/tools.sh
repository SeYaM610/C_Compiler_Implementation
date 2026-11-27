## Run this bash script with command -> 
##  source tools.sh

#!/usr/bin/bash

python3 -m venv venv
source venv/bin/activate

pip install antlr4-tools
antlr4 -v 4.13.2

#For Parse Tree
# antlr4-parse -v 4.13.2 CSubset.g4 start -gui input.c  
# antlr4 -v 4.13.2 CSubset.g4 -Dlanguage=Cpp -no-listener -visitor
