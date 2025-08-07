#pragma once
#include <iostream>
#include <deque>
#include <vector>
#include <list>


// 本质是容器适配器，对底层容器的接口包装一下即可


namespace mySTL{


template<typename T, class Container = std::deque<T>>
class Queue{
private:
    Container container;

public:
    bool empty(){
        return container.empty();
    }

    void push(const T& value){
        container.push_back(value);
    }

    void pop(){
        if(!empty()){
            container.pop_front();
        }else{
            throw std::runtime_error("Empty Queue!");
        }
    }

    size_t size(){
        return container.size();
    }

    T& front(){
        if(!empty()){
            return container.front();
        }else{
            throw std::runtime_error("Empty Queue!");
        }
    }

    T& back(){
        if(!empty()){
            return container.back();
        }else{
            throw std::runtime_error("Empty Queue!");
        }
    }
};


}