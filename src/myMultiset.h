#pragma once

#include <iostream>
#include "myRBTree.h"


namespace mySTL{


template<typename Key>
class Multiset{
private:
    // 红黑树中的Value为size_t，记录有着相同key值的元素个数
    rb_tree<Key, size_t> rbTree;
    size_t size;

public:
    Multiset(): rbTree(){}

    void insert(const Key& key){
        auto cnt = rbTree.at(key);
        if(cnt){
            ++(*cnt);
        }else{
            rbTree.insert(key, 1);
        }
        ++size;
    }

    void erase(const Key& key){
        auto cnt = rbTree.at(key);
        if(cnt){
            --(*cnt);
            if(*cnt == 0){
                rbTree.remove(key);
            }
            --size;
        }
    }

    size_t size() const {
        return size;
    }

    bool empty() const {
        return size == 0;
    }

    // 返回给定key值元素的个数
    size_t count(const Key& key) const {
        size_t* cnt = rbTree.at(key);
        if(cnt){
            return *cnt;
        }else{
            return 0;
        }
    }

    void clear(){
        rbTree.clear();
        size = 0;
    }
};


}