#pragma once
#include <iostream>
#include <algorithm>

template <typename T>
class Queue {
private:
    int MaxSize, size, head, tail;
    T* arr;

public:
    Queue(int _MaxSize = 10) : MaxSize(_MaxSize), size(0), head(0), tail(-1) {
        if (_MaxSize <= 0) throw "error";
        arr = new T[MaxSize];
    }

    ~Queue() { delete[] arr; }

    Queue(const Queue& q) : MaxSize(q.MaxSize), size(q.size), head(0), tail(q.size - 1) {
        arr = new T[MaxSize];
        for (int i = 0; i < size; i++) {
            arr[i] = q.arr[(q.head + i) % q.MaxSize];
        }
    }

    Queue& operator=(const Queue& q) {
        if (this != &q) {
            T* tmp = new T[q.MaxSize];
            for (int i = 0; i < q.size; i++) {
                tmp[i] = q.arr[(q.head + i) % q.MaxSize];
            }
            delete[] arr;
            arr = tmp;
            size = q.size;
            MaxSize = q.MaxSize;
            head = 0;
            tail = q.size - 1;
        }
        return *this;
    }

    bool IsEmpty() const noexcept { return size == 0; }
    bool IsFull() const noexcept { return size == MaxSize; }
    int GetSize() const { return size; }
    int GetHeadInd() const { return head; }
    int GetTailInd() const { return tail; }

    T front() const {
        if (size == 0) throw "error";
        return arr[head];
    }

    T back() const {
        if (size == 0) throw "error";
        return arr[tail];
    }

    T GetElementAt(int index) const {
        if (index < 0 || index >= size) throw "error";
        return arr[(head + index) % MaxSize];
    }

    void push(const T& el) {
        if (IsFull()) throw "error";
        if (tail == MaxSize - 1) tail = -1;
        tail++;
        arr[tail] = el;
        size++;
    }

    T pop() {
        if (IsEmpty()) throw "error";
        T res = arr[head];
        if (head == MaxSize - 1) head = 0; else head++;
        size--;
        if (size == 0) { tail = -1; head = 0; }
        return res;
    }

    void rotate() {
        if (size <= 1) return;
        T temp = arr[head];
        if (head == MaxSize - 1) head = 0; else head++;
        if (tail == MaxSize - 1) tail = 0; else tail++;
        arr[tail] = temp;
    }

    friend std::ostream& operator<<(std::ostream& os, const Queue& q) {
        for (int i = 0; i < q.size; i++) {
            os << q.arr[(q.head + i) % q.MaxSize] << " ";
        }
        return os;
    }
};