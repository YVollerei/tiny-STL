#pragma once

#include <iostream>
#include "myRBTree.h"


namespace mySTL{


template<typename Key, typename Value>
class Map{
private:
    rb_tree<Key, Value> rbTree;

public:
    Map(): rbTree(){}

    void insert(const Key& key, const Value& value){
        rbTree.insert(key, value);
    }

    void erase(const Key& key){
        rbTree.remove(key);
    }

    size_t getSize(){
        return rbTree.getSize();
    }

    bool empty(){
        return rbTree.empty();
    }

    // 判断一个键是否在set中
    bool contains(const Key& key){
        return !rbTree.at(key);
    }

    Value& at(const Key& key){
        Value* val = rbTree.at(key);
        if(val){
            return *val;
        }else{
            throw std::runtime_error("Key not found!");
        }
    }

    Value& operator[](const Key& key){
        Value* val = rbTree.at(key);
        if(val){
            // 如果能找到键，返回对应的value
            return *val;
        }else{
            // 如果找不到键，就在红黑树中插入键值对（value为默认初始化的值），再返回value
            Value defaultVal;
            rbTree.insert(key, defaultVal);
            return *rbTree.at(key);
        }
    }
};


}