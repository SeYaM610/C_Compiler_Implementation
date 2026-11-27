#ifndef SYMBOL_INFO_H
#define SYMBOL_INFO_H

#include <string>
#include <vector>
using namespace std;

class SymbolInfo
{
private:
    string name;
    string type;
    SymbolInfo *next; // next symbol in the same bucket for chaining 

public:
    SymbolInfo()
    {
        name = "";
        type = "";
        next = nullptr;
    }

    SymbolInfo(string name, string type)
    {
        this->name = name;
        this->type = type;
        this->next = nullptr;
    }

    ~SymbolInfo()
    {
    }

    // getters 
    string getName() const { return name; }
    string getType() const { return type; }
    SymbolInfo *getNext() const { return next; }

    //  setters
    void setName(string name) { this->name = name; }
    void setType(string type) { this->type = type; }
    void setNext(SymbolInfo *next) { this->next = next; }
};

#endif
