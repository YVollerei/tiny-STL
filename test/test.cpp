#include <iostream>
#include<string>
#include<sstream>


namespace mySTL{


template<typename T, size_t BufSiz = 16>
class Deque{
private:
    // 使用迭代器来模拟分段连续
    struct _deque_iterator{
        T* cur;             // 迭代器当前指向的位置
        T* first;           // 指向当前缓冲区的头端
        T* last;            // 指向当前缓冲区的尾端
        T** curBuf;         // 指向当前缓冲区在中控器中的位置

        _deque_iterator(T* cur = nullptr, T* first = nullptr, T* last = nullptr, T** curBuf = nullptr):
            cur(cur), first(first), last(last), curBuf(curBuf){}

        // 重载解引用
        T& operator*(){
            return *cur;
        }

        // 两个迭代器之间的距离
        int operator-(const _deque_iterator& rhs) const{
            // 迭代器位置 = 之前缓冲区中所有元素个数（包括空的缓冲区） + 当前缓冲区中在迭代器之前的元素的个数
            int lhsPos = (curBuf - map) * BufSiz + (cur - first);
            int rhsPos = (rhs.curBuf - map) * BufSiz + (rhs.cur - rhs,first);
            return lhsPos - rhsPos; 
        }

        bool operator==(const _deque_iterator& rhs){
            return cur == rhs.cur;
        }

        bool operator!=(const _deque_iterator& rhs){
            return cur != rhs.cur;
        }


        // 前置++
        _deque_iterator& operator++(){
            if(++cur == last){
                // 如果超出当前缓冲区，就跳到下一个缓冲区
                curBuf = curBuf + 1;
                // 进入新的缓冲区时，如果该缓冲区没有初始化，则初始化该缓冲区
                if(*curBuf == nullptr){
                    *curBuf = new T[BufSiz]();
                }
                cur = first = *curBuf;
                last = first + BufSiz;
            }
            return *this;
        }
        // 后置++，调用前置版本实现
        _deque_iterator operator++(int){
            auto tmp = *this;
            ++(*this);
            return tmp;
        }

        // 前置--
        _deque_iterator& operator--(){
            if(cur == first){
                // 如果超出当前缓冲区，就跳到上一个缓冲区
                curBuf = curBuf - 1;
                if(*curBuf == nullptr){
                    *curBuf = new T[BufSiz]();
                }
                first = *curBuf;
                last = first + BufSiz;
                cur = last - 1;
            }else{
                --cur;
            }
            return *this;            
        }
        // 后置--，调用前置版本实现
        _deque_iterator operator--(int){
            auto tmp = *this;
            --(*this);
            return tmp;
        }

        // 重载迭代器算数操作以支持随机访问
        // 需要在使用+=前判断越界问题
        _deque_iterator& operator+=(const int& n){
            // n<0时，委托给operator-=
            if(n < 0){
                return *this -= -n;
            }

            int mvTotal = (cur - first) + n;
            int mvBufCnt = mvTotal / BufSiz;    // 需要移动的缓冲区个数
            if(mvBufCnt == 0){
                // 不需要移动缓冲区的情况
                cur += n;
            }else{
                // 需要移动缓冲区的情况，分别计算缓冲区间距离与缓冲区内距离
                int mvInBuf = mvTotal % BufSiz;
                curBuf += mvBufCnt;
                first = *curBuf;
                last = first + BufSiz;
                cur = first + mvInBuf;
            }
            return *this;
        }

        _deque_iterator operator+(const int& n){
            auto tmp = *this;
            return tmp += n;
        }

        _deque_iterator& operator-=(const int& n){
            if(n < 0){
                return *this += -n;
            }

            int mvTotal = (last - cur - 1) + n;
            int mvBufCnt = mvTotal / BufSiz;    // 需要移动的缓冲区个数
            if(mvBufCnt == 0){
                // 不需要移动缓冲区的情况
                cur -= n;
            }else{
                // 需要移动缓冲区的情况
                int mvInBuf = mvTotal % BufSiz;
                curBuf -= mvBufCnt;
                first = *curBuf;
                last = first + BufSiz;
                cur = last - 1 - mvInBuf;
            }
            return *this;
        }

        _deque_iterator operator-(const int& n){
            auto tmp = *this;
            return tmp -= n;
        }
    };

public:
    friend _deque_iterator;
    using iterator = _deque_iterator;

private:
    iterator start;     // 指向deque中头元素的上一个位置的迭代器（需要保证不越界）
    iterator finish;    // 指向deque中尾元素的下一个位置的迭代器（需要保证不越界）
    size_t size;        // deque中元素的数量
    T** map;            // 中控器数组的起点
    size_t capacity;    // 中控器数组的长度

public:
    Deque(): start(iterator()), finish(iterator()), size(0), map(nullptr), capacity(0){}

    void push_back(const T& value){
        // 检测finish是否越界，如果越界则调用reserve为中控器分配新的空间
        if(capacity == 0 || ((finish.curBuf == map + (capacity - 1)) && (finish.cur == finish.last - 1))){
            reserve(capacity * 2);
        }
        *finish = value;
        ++finish;
        ++size;
        
    }

    void push_front(const T& value){
        // 同上，start越界时为中控器分配新空间
        if(capacity == 0 || ((start.curBuf == map) && (start.cur == start.first))){
            reserve(capacity * 2);
        }
        *start = value;
        --start;
        ++size;
    }

    void pop_back(){
        --finish;
        --size;
    }

    void pop_front(){
        ++start;
        --size;
    }

    size_t getSize(){
        return size;
    }

    void clear(){
        if(capacity == 0){
            return;
        }

        if(start.curBuf != finish.curBuf){
            auto tmp = start.curBuf;
            do{
                // 销毁tmp指向的缓冲区
                delete[] *tmp;
                ++tmp;
            }while(tmp != finish.curBuf);
        }else{
            if(start != finish - 1){
                delete[] *start.curBuf;
            }
        }
        size = 0;
        // 将start与finish都移动到map居中位置
        T** newPos = map + (capacity / 2);
        start = _deque_iterator(*newPos + (BufSiz/2) - 1, *newPos, *newPos+BufSiz, newPos);
        finish = _deque_iterator(*newPos + (BufSiz/2), *newPos, *newPos+BufSiz, newPos);      
    }

    T& operator[](size_t ind){
        if(ind >= size){
            throw std::out_of_range("Index out of range!");
        }
        iterator tmp = start;
        tmp += ind+1;
        return *tmp;
    }

    void printElements(){
        auto tmp = start;
        ++tmp;
        while(tmp != finish){
            std::cout << *tmp << ' ';
            ++tmp;
        }
        std::cout << std::endl;
    }

    ~Deque(){
        clear();
        delete[] map;
    }


private:
    // 重新分配中控器空间
    void reserve(size_t newCapacity){
        // std::cout << "New Capacaity: " << newCapacity << std::endl;

        // 如果capacity为0，则增长为1
        if(capacity == 0){
            T** newMap = new T*[1]();
            newMap[0] = new T[BufSiz]();
            // 都初始化在居中位置
            start = _deque_iterator(*newMap + (BufSiz/2) - 1, *newMap, *newMap+BufSiz, newMap);
            finish = _deque_iterator(*newMap + (BufSiz/2), *newMap, *newMap+BufSiz, newMap);

            map = newMap;
            capacity = 1;
            return;
        }

        // 需要更新start与finish
        if(newCapacity > capacity){
            // 创建新的空间
            T** newMap = new T*[newCapacity]();
            // 仅移动start.curBuf到finish.curBuf之间的缓冲区指针, 移动到新空间的中间位置
            size_t newPos = (newCapacity - (finish.curBuf - start.curBuf + 1)) / 2;
            // 内置指针的移动是noexcept的
            std::move(start.curBuf, finish.curBuf + 1, newMap + newPos);
            delete[] map;
            map = newMap;

            size_t startToFinish = finish.curBuf - start.curBuf;

            size_t startPos = start.cur - start.first;
            T** startBuf = newMap + newPos;
            start = _deque_iterator(*startBuf + startPos, *startBuf, *startBuf + BufSiz, startBuf);

            size_t finishPos = finish.cur - finish.first;
            T** finishBuf = startBuf + startToFinish;
            finish = _deque_iterator(*finishBuf + finishPos, *finishBuf, *finishBuf + BufSiz, finishBuf);

            capacity = newCapacity;
        }
    }
};

}


int main() {
    // 创建一个 Deque 对象
    mySTL::Deque<int, 4> myDeque;

    int N;
    std::cin >> N;
    // 读走回车
    getchar();
    std::string line;
    // 接收命令
    for (int i = 0; i < N; i++) {
        std::getline(std::cin, line);
        std::istringstream iss(line);
        std::string command;
        iss >> command;
        int value;

        if (command == "push_back") {
            iss >> value;
            myDeque.push_back(value);
        }

        if (command == "push_front") {
            iss >> value;
            myDeque.push_front(value);
        }

        if (command == "pop_back") {
            if (myDeque.getSize() == 0) {
                continue;
            }
            myDeque.pop_back();
        }

        if (command == "pop_front") {
            if (myDeque.getSize() == 0) {
                continue;
            }
            myDeque.pop_front();
        }

        if (command == "clear") {
            myDeque.clear();
        }

        if (command == "size") {
            std::cout << myDeque.getSize() << std::endl;
        }

        if (command == "get") {
            iss >> value;
            std::cout << myDeque[value] << std::endl;
        }

        if (command == "print") {
            if (myDeque.getSize() == 0) {
                std::cout << "empty" << std::endl;
            } else {
                myDeque.printElements();
            }
        }
        // myDeque.printElements();
    }
    return 0;
}