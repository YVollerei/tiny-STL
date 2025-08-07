#pragma once
#include <iostream>
#include <vector>
#include <list>
#include <deque>


// 本质是容器适配器，对底层容器的接口包装一下即可

namespace mySTL{


template<typename T, class Container = std::deque<T>>
class Stack{
private:
    Container container;

public:
    bool empty() const {
        return container.empty();
    }

    void push(const T& value){
        container.push_back(value);
    }

    void pop(){
        if(!empty()){
            container.pop_back();
        }else{
            throw std::runtime_error("Empty Stack!");
        }
    }

    size_t size(){
        return container.size();
    }

    T& top(){
        if(!empty()){
            return container.back();
        }else{
            throw std::runtime_error("Empty Stack!");
        }
    }
};


}