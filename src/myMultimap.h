#pragma once

#include <iostream>
#include <list>
#include <algorithm>
#include "myRBTree.h"


namespace mySTL{


template<typename Key, typename Value>
class Multimap{
private:
    // 相同key的value使用list组织
    rb_tree<Key, std::list<Value>> rbTree;
    size_t size;

public:
    Multimap(): rbTree(), size(0){}

    void insert(const Key& key, const Value& value){
        auto = rbTree.at(key);
        if(values){
            value->push_back(value);
        }else{
            rbTree.insert(key, {value});
        }
        ++size;
    }

    // 删除一个key对应的所有value
    void remove(const Key& key){
        auto values = rbTree.at(key);
        if(values){
            size -= values->size();
            rbTree.remove(key);
        }else{
            throw std::runtime_error("Key not find!");
        }
    }

    // 删除一个键值对（只删除第一个匹配的键值对）
    void remove(const Key& key, const Value& value){
        auto values = rbTree.at(key);
        if(values){
            auto it = std::find(values->begin(), values->end(), value);
            if(it != values->end()){
                values->remove(value);
                --size;
                if(values->empty()){
                    rbTree.remove(key);
                }
            }else{
                // 找不到要删除的value
                throw std::runtime_error("Key-Value not find!");
            }
        }else{
            // 找不到要删除的key
            throw std::runtime_error("Key not find!");
        }
    }

    // 获取一个key匹配的value链表
    std::list<Value>* at(const Key& key){
        return rbTree.at(key);
    }

    size_t getSize() const {
        return size;
    }

    bool empty() const {
        return size == 0;
    }
};


}