#pragma once

#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <functional>



namespace mySTL{

template<typename Key, typename Value, typename Hash = std::hash<Key>>
class HashTable{
private:
    struct HashNode{
        Key key;
        Value value;

        explicit HashNode(const Key& key): key(key), value(){}

        HashNode(const Key& key, const Value& value): key(key), value(value){}

        // 重载一系列关系运算符（只对比key），用于适配算法
        bool operator==(const HashNode& rhs){ return key == rhs.key; }

        bool operator!=(const HashNode& rhs){ return key != rhs.key; }

        bool operator>(const HashNode& rhs){ return key > rhs.key; }

        bool operator<(const HashNode& rhs){ return key < rhs.key; }

        bool operator==(const Key& rhs){ return key == rhs; }

        void print() const {
            std::cout << key << ' ' << value << ' ';
        }
    };

private:
    using Bucket = std::list<HashNode>;     // 桶使用list来管理元素
    std::vector<Bucket> buckets;            // 哈希表，本质是桶构成的数组
    Hash hashFunction;      // 哈希函数的函数对象
    size_t tableSize;       // 桶的数量
    size_t elementNum;      // 当前哈希表中元素的数量
    double maxLoadFactor = 0.75;            // 默认的最大负载因子（元素占哈希表百分比达到该因子就进行rehash）

private:
    size_t hash(const Key& key, size_t size = -1) const {
        if(size == -1){
            size = tableSize;
        }
        return hashFunction(key) % size;
    }

    void rehash(size_t newSize){
        newSize = newSize ? newSize : 1;

        std::vector<Bucket> newBuckets(newSize);
        // 遍历所有桶
        for(auto bucket : buckets){
            // 将桶中的所有元素都根据新的tableSize进行rehash
            for(auto node : bucket){
                size_t newInd = hash(node.key, newSize);
                newBuckets[newInd].push_back(node);
            }
        }
        buckets = std::move(newBuckets);
        tableSize = newSize;
    }

public:
    HashTable(const size_t& size = 10, const Hash& hashFunction = Hash()):
        buckets(size), hashFunction(hashFunction), tableSize(size), elementNum(0){};

    void insert(const Key& key, const Value& value){
        if(elementNum + 1 > tableSize * maxLoadFactor){
            rehash(tableSize * 2);
        }

        // 在对应桶中搜索key，key不在桶中时才插入
        Bucket& bucket = buckets[hash(key)];
        if(std::find(bucket.begin(), bucket.end(), key) == bucket.end()){
            bucket.push_back(HashNode(key, value));
            ++elementNum;
        }
    }

    void insertKey(const Key& key){
        insert(key, Value());
    }

    void erase(const Key& key){
        Bucket& bucket = buckets[hash(key)];
        auto it = std::find(bucket.begin(), bucket.end(), key);
        if(it != bucket.end()){
            bucket.erase(it);
            --elementNum;
        }
    }

    Value* find(const Key& key){
        Bucket& bucket = buckets[hash(key)];
        auto it = std::find(bucket.begin(), bucket.end(), key);
        if(it != bucket.end()){
            return &(it->value);
        }else{
            return nullptr;
        }
    }

    size_t size(){
        return elementNum;
    }

    void print(){
        for(const auto& bucket : buckets){
            for(const auto& node : bucket){
                node.print();
            }
        }
        std::cout << std::endl;
    }

    void clear(){
        buckets.clear();
        tableSize = 0;
        elementNum = 0;
    }

};

}