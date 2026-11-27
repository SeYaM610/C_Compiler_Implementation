#ifndef SCOPE_TABLE_H
#define SCOPE_TABLE_H

#include <iostream>
#include <string>
#include <vector>
#include <utility> 
#include "2205097_SymbolInfo.h"
using namespace std;

class ScopeTable
{
private:
    SymbolInfo **table; // array of pointers to SymbolInfo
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

    SymbolInfo **getTable() { return this->table; }


    int getId() const { return id; }
    ScopeTable *getParentScope() const { return parentScope; }
    // void setParentScope(ScopeTable *parentScope) { this->parentScope = parentScope; }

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

        cout << "Inserted in ScopeTable# " << id << " at position " << bucket + 1 << ", " << position << endl;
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
                cout << "'" << name << "' found in ScopeTable# " << id<< " at position " << bucket + 1 << ", " << position << endl;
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

                cout << "Deleted '" << name << "' from ScopeTable# " << id << " at position " << bucket + 1 << ", " << position << endl;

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
        for (int i = 0; i < indent; i++)
            cout << '\t';

        cout << "ScopeTable# " << id<< endl;
        for (int i = 0; i < numBuckets; i++)
        {
            for (int i = 0; i < indent; i++)
                cout << '\t';

            cout << i + 1 << "--> ";
            if (table[i] != nullptr)
            {

                SymbolInfo *cur = table[i];
                while (cur != nullptr)
                {
                    string type = cur->getType();
                    string arr[50];
                    int count = 0;
                    stringstream ss(type);
                    while (ss >> arr[count])
                    {
                        count++;
                    }
                    if (arr[0] == "STRUCT" || arr[0] == "UNION")
                    {
                        cout << "<" << cur->getName() << "," << arr[0] << ",{";
                        for (int i = 1; i < count; i += 2)
                        {
                            cout << "(" << arr[i] << "," << arr[i + 1] << ")";
                            if (i + 2 >= count)
                                cout << "}> ";
                            else
                                cout << ",";
                        }
                    }
                    else if (arr[0] == "FUNCTION")
                    {
                        cout << "<" << cur->getName() << "," << arr[0] << "," << arr[1] << "<==(";
                        for (int i = 2; i < count; i++)
                        {
                            cout << arr[i];
                            if (i + 1 == count)
                                cout << ")> ";
                            else
                                cout << ",";
                        }
                    }
                    else
                    {
                        cout << "<" << cur->getName() << "," << cur->getType() << "> ";
                    }
                    cur = cur->getNext();
                }
            }
            cout << endl;
        }
    }
};

#endif
