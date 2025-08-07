#pragma once

#include <iostream>
#include "myRBTree.h"


namespace mySTL{


template<typename Key>
class Set{
private:
    rb_tree<Key, Key> rbTree;

public:
    Set(): rbTree(){}

    void insert(const Key& key){
        rbTree.insert(key, key);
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
};


}