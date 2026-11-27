#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <iostream>
#include <string>
#include "ScopeTable.h"
#include "SymbolInfo.h"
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
       
        currentScope = new ScopeTable(numBuckets, 1,0, nullptr);
        // cout << '\t' << "ScopeTable# ";
        // currentScope->printScopeCount();
        // cout << " created" << endl;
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
       
        ScopeTable *newScope = new ScopeTable(numBuckets, currentScope->getChildCount() + 1, 0, currentScope);
        currentScope->incChildCount();

        currentScope = newScope;
        
        // cout << "ScopeTable# ";
        // currentScope->printScopeCount();
        // cout << " created" << endl;
    }


    void exitScope()
    {
        if (currentScope->getParentScope() == nullptr)
        {
            cout << "Cannot exit the root/global scope" << endl;
            return;
        }


        ScopeTable *toDelete = currentScope;
        // cout << "ScopeTable# ";
        // toDelete->printScopeCount();
        // cout << " removed" << endl;
        currentScope = currentScope->getParentScope();
        delete toDelete;
    }

    void fullexitScope()
    {
        while (currentScope != nullptr)
        {
            ScopeTable *toDelete = currentScope;
        //     cout << "ScopeTable# ";
        // toDelete->printScopeCount();
        // cout << " removed" << endl;
            currentScope = currentScope->getParentScope();
            delete toDelete;
        }
    }

    bool insert(const string &name, const string &type, const string &typeName,bool isArray,string returnType,int offset)
    {
        return currentScope->insert(name, type, typeName,isArray, returnType,offset);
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
    SymbolInfo *lookUpLocal(const string &name) const
    {
        // ScopeTable *scope = currentScope;
        // while (scope != nullptr)
        // {
            SymbolInfo *result = currentScope->lookUp(name);
            if (result != nullptr)
                return result;
        //     scope = scope->getParentScope();
        // }
        return nullptr;
    }

    void printCurrentScopeTable() 
    {
        currentScope->print(0);
    }

    void printAllScopeTable() 
    {
        ScopeTable *scope = currentScope;
        int indent = 0;
        while (scope != nullptr)
        {
            scope->print(indent);
            scope = scope->getParentScope();
        }
    }
};

#endif