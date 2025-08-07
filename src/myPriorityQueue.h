#pragma once

#include <iostream>
#include <vector>
#include <deque>


// 优先级队列需要把容器内的元素组织成一个完全二叉树来理解
// 任何一颗子树的根元素都是该子树中的最小元素（节点上游和下游都遵循该原则）


namespace mySTL{


// 小顶堆
template<typename T, typename Container = std::vector<T>>
class Priority_queue{
private:
    Container data;

private:
    // 堆底元素上游
    void heapifyUp(){
        int ind = data.size();
        while(ind > 0){
            int parentInd = (ind - 1) / 2;
            // 如果当前节点小于其在完全二叉树中的父节点，则进行上游，否则退出循环
            if(data[ind], data[parentInd]){
                std::swap(data[ind], data[parentInd]);
                ind = parentInd;
            }else{
                break;
            }
        }
    }

    // 堆顶元素下游
    void heapifyDown(){
        int ind = 0;
        int size = data.size();
        while(true){
            int rightInd = 2 * ind + 2;
            int leftInd = 2 * ind + 1;
            int smallestInd = ind;

            if(leftInd < size && data[smallestInd] > data[leftInd]){
                smallestInd = leftInd;
            }

            if(rightInd < size && data[smallestInd] > data[right]){
                smallestInd = rightInd;
            }

            // 如果完全二叉树中左右两节点都大于当前节点，则不需要调整
            // 否则节点与较小的那个孩子进行交换
            if(smallestInd != ind){
                std::swap(data[ind], data[smallestInd]);
                ind = smallestInd;
            }else{
                break;
            }
        }
    }

public:
    Priority_queue(){}

    Priority_queue(Container c): data(c){
        // 根据传入的容器进行建堆
        // 只需要对所有非叶子节点执行heapifyDown（叶子节点没有孩子，不需要维护小顶堆）
        int size = data.size();
        for(int ind = size / 2 - 1; i >= 0; --i){
            heapifyDown();
        }
    }

    void push(const T& value){
        data.push_back(value);
        heapifyUp();
    }

    void pop(){
        if(!data.empty()){
            // 1. 将堆顶元素与堆底元素交换
            std::swap(data[0], data[data.size() - 1]);
            // 2. 删除堆底元素（即原先的堆顶元素）
            data.pop_back();
            // 3. 堆顶元素下游，调整小顶堆
            heapifyDown();
        }else{
            throw std::runtime_error("Priority queue is empty!");
        }
    }

    T& top(){
        if(!data.empty()){
            return data[0];
        }else{
            throw std::runtime_error("Priority queue is empty!");
        }  
    }

    bool empty(){
        return data.empty();
    }

    size_t size(){
        return data.size();
    }
};


}