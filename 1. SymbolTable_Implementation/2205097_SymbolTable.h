#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <iostream>
#include <string>
#include "2205097_ScopeTable.h"
#include "2205097_SymbolInfo.h"
using namespace std;

class SymbolTable
{
private:
    ScopeTable *currentScope;
    int numBuckets;
    int scopeCount;

public:
    SymbolTable(int numBuckets)
    {
        this->numBuckets = numBuckets;
        this->scopeCount = 1;
       
        currentScope = new ScopeTable(numBuckets, 1, nullptr);
        cout << '\t' << "ScopeTable# " << scopeCount << " created" << endl;
    }

    ~SymbolTable()
    {
        while (currentScope != nullptr)
        {
            ScopeTable *parent = currentScope->getParentScope();
            delete currentScope;
            currentScope = parent;
        }
    }

    void enterScope()
    {
        scopeCount++;
       
        ScopeTable *newScope = new ScopeTable(numBuckets, scopeCount, currentScope);

        currentScope = newScope;
        cout << '\t' << "ScopeTable# " << scopeCount << " created" << endl;
    }

    void exitScope()
    {
        if (currentScope->getParentScope() == nullptr)
        {
            cout << "Cannot exit the root/global scope" << endl;
            return;
        }

        ScopeTable *toDelete = currentScope;
        cout << '\t' << "ScopeTable# " << toDelete->getId() << " removed" << endl;
        currentScope = currentScope->getParentScope();
        delete toDelete;
    }

    void fullexitScope()
    {
        while (currentScope != nullptr)
        {
            ScopeTable *toDelete = currentScope;
            cout << "ScopeTable# " << toDelete->getId() << " removed" << endl;
            currentScope = currentScope->getParentScope();
            delete toDelete;
        }
    }

    bool insert(const string &name, const string &type)
    {
        return currentScope->insert(name, type);
    }

    bool remove(const string &name)
    {
        return currentScope->deleteSymbol(name);
    }

    SymbolInfo *lookUp(const string &name) const
    {
        ScopeTable *scope = currentScope;
        while (scope != nullptr)
        {
            SymbolInfo *result = scope->lookUp(name);
            if (result != nullptr)
                return result;
            scope = scope->getParentScope();
        }
        return nullptr;
    }

    void printCurrentScopeTable() const
    {
        currentScope->print(0);
    }

    void printAllScopeTable() const
    {
        ScopeTable *scope = currentScope;
        int indent = 0;
        while (scope != nullptr)
        {
            scope->print(indent);
            indent++;
            scope = scope->getParentScope();
        }
    }
};

#endif