#include "HashTable.h"
HashTable::HashTable(size_t capacity) : capacity(capacity), size(0) 
{
    table.resize(capacity);
}
size_t HashTable::hashFunction(const string& key) const 
{
    size_t hash = 0;
    for (char c : key) 
    {
        hash = (hash * 31 + c) % capacity;
    }
    return hash;
}
void HashTable::insert(const string& key, const string& value) 
{
    size_t index = hashFunction(key);
    for (auto& kv : table[index]) 
    {
        if (kv.key == key) 
        {
            kv.value = value;
            return;
        }
    }
    table[index].emplace_back(KeyValue{ key, value });
    size++;
}
bool HashTable::search(const string& key, string& value) const
{
    size_t index = hashFunction(key);
    for (const auto& kv : table[index]) 
    {
        if (kv.key == key)
        {
            value = kv.value;
            return true;
        }
    }
    return false;
}
void HashTable::remove(const string& key)
{
    size_t index = hashFunction(key);
    auto& chain = table[index];
    for (auto it = chain.begin(); it != chain.end(); ++it) 
    {
        if (it->key == key) 
        {
            chain.erase(it);
            size--;
            return;
        }
    }
}
bool HashTable::contains(const string& key) const
{
    string temp;
    return search(key, temp);
}
size_t HashTable::getSize() const 
{
    return size;
}
