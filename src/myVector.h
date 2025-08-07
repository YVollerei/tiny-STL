#pragma once

#include <iostream>
#include <type_traits>
#include <stdexcept>


// 难点：
// 1. reserve操作重新分配空间，如果元素有noexcept的移动构造，则调用移动操作搬运元素
//    · 使用std::copy或std::move来批量拷贝/移动元素
// 2. 如何保证移动构造与移动赋值的noexcpt?
//    · 移动构造：使用try-catch来保证如果抛出异常则容器回滚到默认构造状态
//    · 移动赋值：基于移动构造的noexcept性，建立一个容器的临时对象，基于该临时对象进行swap操作



namespace mySTL{

template<typename T>
class Vector{
public:
    using value_type = T;
    using iterator = T*;

private:
    iterator elements;      // 指向容器中第一个元素
    size_t size;            // 当前元素个数
    size_t capacity;        // 当前分配空间大小

public:
    // 默认构造函数
    Vector(): elements(nullptr), size(0), capacity(0){}

    // 析构函数
    ~Vector(){
        delete[] elements;
    }

    // 拷贝构造
    Vector(const Vector<T>& rhs): size(rhs.size), capacity(rhs.capacity){
        elements = new T[capacity];
        std::copy(rhs.elements, rhs.elements + size, elements);
    }

    // 移动构造
    Vector(Vector<T>&& rhs) noexcept: size(rhs.size), capacity(rhs.capacity), elements(nullptr){
        try{
            if(rhs.elements){
                elements = new T[capacity];
                std::move(rhs.elements, rhs.elements + size, elements);
            }
        }catch(...){
            // 如果出现异常则将所有状态回滚
            std::cerr << "Move construct fail!" << std::endl;
            delete[] elements;
            elements = nullptr;
            size = 0;
            capacity = 0;
        }   
    }

    // 拷贝赋值
    Vector& operator=(const Vector<T>& rhs){
        if(this != &rhs){
            size = rhs.size;
            capacity = rhs.capacity;

            delete[] elements;
            elements = new T[capacity];
            std::copy(rhs.elements, rhs.elements+size, elements);
        }
        return *this;
    }

    // 移动赋值
    Vector& operator=(Vector<T>&& rhs) noexcept{
        if(this != &rhs){
            // 依赖noexcept的移动构造创建一个临时对象
            Vector<T> temp(std::move(rhs));

            // 使用std::swap与临时对象交换状态
            std::swap(size, temp.size);
            std::swap(capacity, temp.capacity);
            delete[] elements;
            std::swap(elements, temp.elements);
        }
        return *this;
    }


    // 返回头尾迭代器
    iterator begin(){
        return elements;
    }
    iterator end(){
        return elements + size;
    }
    const iterator begin() const{
        return elements;
    }
    const iterator end() const{
        return elements + size;
    }

    // 获取size和capacity
    size_t getSize() const{
        return size;
    }
    size_t getCapacity() const{
        return capacity;
    }  

    // 将元素插入尾部
    void push_back(const T& rhs){
        if(size == capacity){
            // 如果当前size以及占满了之前分配的内存，则需要寻找新的空间
            // 新的capacity：如果非0则两倍增长，否则变为1
            reserve(capacity ? 2*capacity : 1);
        }
        elements[size++] = rhs;
    }

    // const与非const版本的索引操作
    const T& operator[](size_t index) const{
        if(index >= size){
            throw std::out_of_range("Index out of range!");
        }
        return elements[index];
    }
    T& operator[](size_t index){
        // 委托给const版本实现
        return const_cast<T&>(static_cast<const Vector&>(*this)[index]);
    }

    // 在指定位置插入元素
    void insert(size_t index, const T& value){
        if(index > size){
            throw std::out_of_range("Index out of range!");
        }
        if(size == capacity){
            reserve(capacity ? 2*capacity : 1);
        }
        for(size_t i = size; i > index; --i){
            // T有noexcept版本的移动赋值时使用移动操作，否则使用拷贝操作
            if(std::is_nothrow_move_assignable<T>::value){
                elements[i] = std::move(elements[i - 1]);
            }else{
                elements[i] = elements[i - 1];
            }
        }
        elements[index] = value;
        ++size;
    }

    // 删除末尾元素（逻辑删除）
    void pop_back(){
        if(size > 0){
            --size;
        }
    }

    // 清空数据（逻辑删除）
    void clear(){
        size = 0;
    }

    // 打印元素
    void printElements() const{
        for(size_t i = 0; i < size; ++i){
            std::cout << elements[i] << ' ';
        }
        std::cout << std::endl;
    }

private:
    // 重新分配空间
    void reserve(size_t newCapacity){
        std::cout << "new capacity: " << newCapacity << '\n';
        if(newCapacity > capacity){
            // 创建新的空间
            iterator newElements = new T[newCapacity];
            // 如果有noexcept的移动构造，则使用移动操作，否则使用拷贝操作
            if(std::is_nothrow_move_constructible<T>::value){
                std::cout << "new space: using move" << std::endl;
                std::move(elements, elements + size, newElements);
            }else{
                std::cout << "new space: using copy" << std::endl;
                std::copy(elements, elements + size, newElements);
            }
            delete[] elements;
            elements = newElements;     // 更新第一个元素指向
            capacity = newCapacity;     // 更新分配内存大小
        }
    }
};

}