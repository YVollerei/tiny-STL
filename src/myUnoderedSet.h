#pragma once

#include <iostream>
#include "myHastTable.h"


namespace mySTL{


template<typename Key>
class Unodered_set{
private:
    HashTable<Key, Key> hashTable;

public:
    Unordered_set(): hashTable(){};

    void insert(const Key& key){
        hashTable.insertKey(key);
    }

    void erase(const Key& key){
        hashTable.erase(key);
    }

    bool find(const Key& key) const {
        return hashTable.find(key);
    }

    size_t size() const {
        return hashTable.size();
    }

    bool empty() const {
        return getSize() == 0;
    }

    void clear(){
        hashTable.clear();
    }
};


}