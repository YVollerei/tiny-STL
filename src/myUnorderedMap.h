#pragma once

#include <iostream>
#include "myHastTable.h"


namespace mySTL{


template<typename Key, typename Value>
class Unodered_map{
private:
    HashTable<Key, Value> hashTable;

public:
    Unordered_set(): hashTable(){};

    void insert(const Key& key, const Value& value){
        hashTable.insert(key, value);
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

    Value& operator[](const Key& key){
        // 如果找不到索引就新插入该索引
        if(!(auto it = hashTable.find(key))){
            hashTable.insertKey(key);
            it = hashTable.find(key);
        }
        return *it;
    }
};


}