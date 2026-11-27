#ifndef SCOPE_TABLE_H
#define SCOPE_TABLE_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <utility>
#include "SymbolInfo.h"
using namespace std;

class ScopeTable
{
private:
    SymbolInfo **table; // array of pointers to SymbolInfo
    int numBuckets;
    int id;
    int childCount;
    ScopeTable *parentScope;

    vector<pair<int, pair<string, bool>>> assignSymbols;

    // unsigned int SDBMHash(const string &str, unsigned int num_buckets)
    // {
    //     unsigned int hash = 0;
    //     unsigned int len = (unsigned int)str.length();

    //     for (unsigned int i = 0; i < len; i++)
    //     {
    //         hash = ((unsigned char)str[i] + (hash << 6) + (hash << 16) - hash) % num_buckets;
    //     }
    //     return hash;
    // }
    unsigned int SDBMHash(const std::string &name, unsigned int num_buckets)
    {
        unsigned long sum = 0;
        for (char c : name)
            sum += (unsigned char)c;
        return (int)(sum % num_buckets);
    }
    ofstream lexLogFile;

public:
    ScopeTable(int n, int id, int childCount, ScopeTable *parentScope)
    {
        if (!lexLogFile.is_open())
        {
            lexLogFile.open("lexLogFile.txt", ios::app);
            if (!lexLogFile)
            {
                cerr << "Error opening lexLogFile.txt" << endl;
                return;
            }
        }
        lexLogFile.flush();

        this->numBuckets = n;
        this->id = id;
        this->childCount = childCount;
        this->parentScope = parentScope;

        table = new SymbolInfo *[numBuckets];
        for (int i = 0; i < numBuckets; i++)
            table[i] = nullptr;
    }

    ~ScopeTable()
    {
        for (int i = 0; i < numBuckets; i++)
        {
            SymbolInfo *cur = table[i];
            while (cur != nullptr)
            {
                SymbolInfo *toDelete = cur;
                cur = cur->getNext();
                delete toDelete;
            }
            table[i] = nullptr;
        }
        delete[] table;
        table = nullptr;
    }
    int getChildCount() { return this->childCount; }
    void incChildCount() { this->childCount++; }
    SymbolInfo **getTable() { return this->table; }

    // void printScopeCount()
    // {
    //     if (this->parentScope != nullptr)
    //     {
    //         this->parentScope->printScopeCount();
    //         lexLogFile << "." << this->id;
    //     }
    //     else
    //     {
    //         lexLogFile << this->id;
    //         lexLogFile.flush();
    //     }
    // }
    string getScopeCount()
    {
        if (parentScope != nullptr)
            return parentScope->getScopeCount() + "." + to_string(id);

        return to_string(id);
    }

    int getId() const { return id; }
    ScopeTable *getParentScope() const { return parentScope; }
    // void setParentScope(ScopeTable *parentScope) { this->parentScope = parentScope; }

    bool insert(const string &name, const string &type, const string &typeName, bool isArray, string returnType,int offset)
    {
        unsigned int bucket = SDBMHash(name, numBuckets);

        SymbolInfo *cur = table[bucket];
        int position = 1;
        while (cur != nullptr)
        {
            if (cur->getName() == name)
                return false; // already exists in this scope
            cur = cur->getNext();
            position++;
        }

        SymbolInfo *newSymbol = new SymbolInfo(name, type, typeName, isArray, returnType,offset);

        if (table[bucket] == nullptr)
        {
            table[bucket] = newSymbol;
        }
        else
        {
            SymbolInfo *temp = table[bucket];
            while (temp->getNext() != nullptr)
                temp = temp->getNext();
            temp->setNext(newSymbol);
        }

        // cout << "Inserted in ScopeTable# ";
        // this->printScopeCount();
        // cout << " at position " << bucket + 1 << ", " << position << endl;
        return true;
    }

    SymbolInfo *lookUp(const string &name)
    {
        unsigned int bucket = SDBMHash(name, numBuckets);
        SymbolInfo *cur = table[bucket];
        int position = 1;
        while (cur != nullptr)
        {
            if (cur->getName() == name)
            {
                // cout << "'" << name << "' found in ScopeTable# ";
                // this->printScopeCount();
                // cout << " at position " << bucket + 1 << ", " << position << endl;
                return cur;
            }
            cur = cur->getNext();
            position++;
        }
        return nullptr;
    }

    bool deleteSymbol(const string &name)
    {
        unsigned int bucket = SDBMHash(name, numBuckets);
        SymbolInfo *cur = table[bucket];
        SymbolInfo *prev = nullptr;
        int position = 1;

        while (cur != nullptr)
        {
            if (cur->getName() == name)
            {
                if (prev == nullptr)
                    table[bucket] = cur->getNext();
                else
                    prev->setNext(cur->getNext());

                // cout << "Deleted '" << name << "' from ScopeTable# ";
                // this->printScopeCount();
                // cout << " at position " << bucket + 1 << ", " << position << endl;

                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->getNext();
            position++;
        }
        return false;
    }

    void print(int indent)
    {
        // lexLogFile << "ScopeTable# ";
        // lexLogFile.flush();
        // this->printScopeCount();
        // lexLogFile << endl;
        lexLogFile << "ScopeTable# "
                   << getScopeCount()
                   << '\n';
        for (int i = 0; i < numBuckets; i++)
        {
            if (table[i] != nullptr)
            {
                lexLogFile << i + 1 << "--> ";
                SymbolInfo *cur = table[i];
                // bool first = true;
                while (cur != nullptr)
                {
                    string type = cur->getType();

                    lexLogFile << "<" << cur->getName() << "," << cur->getType() << "> ";

                    // first = false;
                    cur = cur->getNext();
                }
                lexLogFile << endl;
            }
        }
        lexLogFile << endl;
    }
};

#endif
