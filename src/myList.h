#pragma once

#include <iostream>
#include <stdexcept>


namespace mySTL{

template<typename T>
class List{
public:
    template<typename L>
    friend std::ostream& operator<<(std::ostream& cout, const List<L>& myList);

private:
    struct Node{
        T value;
        Node* next;
        Node* prev;

        Node(): value(0), next(nullptr), prev(nullptr){}
        Node(const T& value): value(value), next(nullptr), prev(nullptr){}
    };

    // 循环链表，头节点和尾节点合并为一个节点
    // next指向头节点，prev指向尾节点
    Node* headTail;
    size_t size;

public:
    List(): headTail(nullptr), size(0){
        headTail = new Node();
        // 头尾节点初始状态next与prev都指向自身
        headTail->next = headTail;
        headTail->prev = headTail;
    }

    void push_back(const T& value){
        auto newNode = new Node(value);
        newNode->prev = headTail->prev;
        newNode->next = headTail;
        headTail->prev->next = newNode;   
        headTail->prev = newNode;
        ++size;
    }

    void push_front(const T& value){
        auto newNode = new Node(value);
        newNode->prev = headTail;
        newNode->next = headTail->next;
        headTail->next->prev = newNode;   
        headTail->next = newNode;   
        ++size;     
    }

    void pop_back(){
        if(size > 0){
            auto temp = headTail->prev;
            temp->prev->next = headTail;
            headTail->prev = temp->prev;
            delete temp;
            --size;
        }
    }

    void pop_front(){
        if(size > 0){
            auto temp = headTail->next;
            temp->next->prev = headTail;
            headTail->next = temp->next;
            delete temp;
            --size;           
        }
    }

    void remove(const T& value){
        auto curNode = headTail->next;
        while(curNode != headTail){
            if(curNode->value == value){
                auto temp = curNode;
                curNode = curNode->next;
                temp->prev->next = curNode;
                curNode->prev = temp->prev;
                delete temp;
                --size;
            }else{
                curNode = curNode->next;
            }
        }
    }

    void clear(){
        auto curNode = headTail->next;
        while(curNode != headTail){
            auto temp = curNode;
            curNode = curNode->next;
            delete temp;
        }
        headTail->prev = headTail;
        headTail->next = headTail;
        size = 0;
    }

    size_t getSize(){
        return size;
    }

    T& operator[](size_t index){
        auto curNode = headTail->next;
        while(index){
            curNode = curNode->next;
            --index;
        }
        return curNode->value;
    }

    void printElements(){
        std::cout << *this;
    }

    ~List(){
        clear();
        delete headTail;
    }
};


template<typename T>
std::ostream& operator<<(std::ostream& cout, const List<T>& myList){
    auto curNode = myList.headTail->next;
    while(curNode != myList.headTail){
        cout << curNode->value << ' ';
        curNode = curNode->next;
    }
    cout << std::endl;
    return cout;
}

}