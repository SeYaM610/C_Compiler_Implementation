#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "2205097_SymbolTable.h"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
        return 1;
    }

    ifstream fin(argv[1]);
    if (!fin.is_open())
    {
        cerr << "Error: could not open input file '" << argv[1] << "'" << endl;
        return 1;
    }

    ofstream fout(argv[2]);
    if (!fout.is_open())
    {
        cerr << "Error: could not open output file '" << argv[2] << "'" << endl;
        return 1;
    }

    streambuf *originalCoutBuf = cout.rdbuf();
    cout.rdbuf(fout.rdbuf());

    int numBuckets = 0;
    string firstLine;
    getline(fin, firstLine);
    {
        istringstream iss(firstLine);
        iss >> numBuckets;
    }

    SymbolTable *symbolTable = new SymbolTable(numBuckets);

    int cmdCount = 0;
    string line;
    while (getline(fin, line))
    {
        if (line.find_first_not_of(" \t\r\n") == string::npos)
            continue;

        istringstream iss(line);
        string code;
        iss >> code;
        if (code.empty())
            continue;

        char op = code[0];

        cmdCount++;

        ostringstream capture;
        streambuf *realBuf = cout.rdbuf();
        cout.rdbuf(capture.rdbuf());

        if (op == 'I')
        {
            string name, token, type;
            iss >> name;
            bool first = true;
            while (iss >> token)
            {
                if (!first)
                    type += " ";
                type += token;
                first = false;
            }
            bool success = symbolTable->insert(name, type);
            if (!success)
            {
                cout << "'" << name << "' already exists in the current ScopeTable" << endl;
            }
        }
        else if (op == 'L')
        {
            string name, extra;
            iss >> name;

            if (name.empty() || (iss >> extra))
            {
                cout << "Number of parameters mismatch for the command L" << endl;
            }
            else
            {
                SymbolInfo *result = symbolTable->lookUp(name);
                if (result == nullptr)
                {
                    cout << "'" << name << "' not found in any of the ScopeTables" << endl;
                }
            }
        }
        else if (op == 'D')
        {
            string name, extra;
            iss >> name;

            if (name.empty() || (iss >> extra))
            {
                cout << "Number of parameters mismatch for the command D" << endl;
            }
            else
            {
                bool success = symbolTable->remove(name);
                if (!success)
                {
                    cout << "Not found in the current ScopeTable" << endl;
                }
            }
        }
        else if (op == 'P')
        {
            string sub;
            iss >> sub;
            if (!sub.empty() && sub[0] == 'A')
                symbolTable->printAllScopeTable();
            else if (!sub.empty() && sub[0] == 'C')
                symbolTable->printCurrentScopeTable();
            else
                cout << "INVALID" << endl;
        }
        else if (op == 'S')
        {
            symbolTable->enterScope();
        }
        else if (op == 'E')
        {
            symbolTable->exitScope();
        }
        else if (op == 'Q')
        {
            symbolTable->fullexitScope();
        }
        else
            cout << "INVALID" << endl;

        cout.rdbuf(realBuf);

        cout << "Cmd " << cmdCount << ": " << line << endl;

        string captured = capture.str();
        istringstream capStream(captured);
        string outLine;
        while (getline(capStream, outLine))
        {
            cout << "\t" << outLine << endl;
        }
        if (op == 'Q')
            break;
    }

    delete symbolTable;

    cout.rdbuf(originalCoutBuf);

    fin.close();
    fout.close();

    return 0;
}
