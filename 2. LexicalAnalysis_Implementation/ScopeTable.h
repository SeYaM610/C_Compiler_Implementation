#ifndef SCOPE_TABLE_H
#define SCOPE_TABLE_H

#include <iostream>
#include <string>
#include "SymbolInfo.h"
using namespace std;


class ScopeTable
{
private:
    SymbolInfo **table;   // array of pointers to SymbolInfo
    int numBuckets;
    int id;               
    ScopeTable *parentScope;

    
    unsigned int SDBMHash(const string &str, unsigned int num_buckets) 
    {
        unsigned int hash = 0;
        unsigned int len = (unsigned int)str.length();

        for (unsigned int i = 0; i < len; i++)
        {
            hash = ((unsigned char)str[i] + (hash << 6) + (hash << 16) - hash) % num_buckets;
        }
        return hash;
    }

public:
    ScopeTable(int n, int id, ScopeTable *parentScope)
    {
        this->numBuckets = n;
        this->id = id;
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

    int getId() const { return id; }
    ScopeTable *getParentScope() const { return parentScope; }
    void setParentScope(ScopeTable *parentScope) { this->parentScope = parentScope; }

    bool insert(const string &name, const string &type)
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

        SymbolInfo *newSymbol = new SymbolInfo(name, type);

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

        cout << "Inserted in ScopeTable# " << id
             << " at position " << bucket+1 << ", " << position << endl;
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
                cout << "Found in ScopeTable# " << id
                     << " at position " << bucket+1 << ", " << position << endl;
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

                cout << "Deleted '" << name << "' from ScopeTable# " << id
                     << " at position " << bucket+1 << ", " << position << endl;

                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->getNext();
            position++;
        }
        return false;
    }

    void print() const
    {
        cout << "ScopeTable# " << id << endl;
        for (int i = 0; i < numBuckets; i++)
        {
            cout << i << " --> ";
            if (table[i] != nullptr)
            {
                
                SymbolInfo *cur = table[i];
                bool first = true;
                while (cur != nullptr)
                {
                    if (!first)
                        cout << " --> ";
                    cout << "<" << cur->getName() << "," << cur->getType() << ">";
                    first = false;
                    cur = cur->getNext();
                }
                
            }
            cout << endl;
        }
    }
};

#endif
