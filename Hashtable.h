#pragma once 

#include "vector"
#include <string>
#include <list>
#include <iostream>

using namespace std;
class HashTable 
{
private:
    struct KeyValue 
    {
        string key; 
        string value;
    };
    vector<list<KeyValue>> table;
    size_t capacity;             
    size_t size;                 
    size_t hashFunction(const string& key) const; 
public:
    HashTable(size_t capacity = 100);
    ~HashTable() = default;
    void insert(const string& key, const string& value);
    bool search(const string& key, string& value) const;
    bool contains(const string& key) const;
    void remove(const string& key);
    size_t getSize() const;
};
