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

    string typeName;
    bool isArray;
    int arraySize;

    bool isFunction;

    string returnType;
    vector<string> parameterList;
    int numOfParameters;

    int offset;

public:
    SymbolInfo()
    {
        name = "";
        type = "";
        next = nullptr;
    }

    SymbolInfo(string name, string type, string typeName, bool isArray, string returnType, int offset)
    {
        this->name = name;
        this->type = type;
        this->next = nullptr;

        this->typeName = typeName;
        this->isArray = isArray;
        this->returnType = returnType;
        this->numOfParameters = 0;

        this->offset = offset;
    }

    ~SymbolInfo()
    {
    }

    // getters
    string getName() const { return name; }
    string getType() const { return type; }
    SymbolInfo *getNext() const { return next; }
    string getTypeName() const { return typeName; } // Parameter or Local variable
    bool getIfArray() const { return isArray; }
    string getReturnType() const { return returnType; }
    int getNumOfParameters() const { return numOfParameters; }
    vector<string> getParamList() { return parameterList; }

    int getOffset()
    {
        if (typeName == "Param")
            return (offset * 4) + 4;
        else
            return offset * 4;
    }

    //  setters
    void setName(string name) { this->name = name; }
    void setType(string type) { this->type = type; }
    void setNext(SymbolInfo *next) { this->next = next; }
    void setParamList(vector<string> parameterList) { this->parameterList = parameterList; }
    void setParamCount(int numOfParameters) { this->numOfParameters = numOfParameters; }
};

#endif
