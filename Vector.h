#pragma once

#include <stdexcept>
#include <iostream>

using namespace std;
template <typename T>
class Vector
{
private:
    T* data;         
    size_t capacity;   
    size_t size;     
    void resize() 
    {
        capacity = (capacity == 0) ? 1 : capacity * 2;
        T* newData = new T[capacity];
        for (size_t i = 0; i < size; ++i)
        {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }
public:
    Vector() : data(nullptr), capacity(0), size(0) {}
    ~Vector() 
    {
        delete[] data;
    }
    size_t getSize() const 
    {
        return size;
    }
    size_t getCapacity() const 
    {
        return capacity;
    }
    T& operator[](size_t index) 
    {
        if (index >= size) 
        {
            throw out_of_range("<<INDEX OUT OF RANGE>>");
        }
        return data[index];
    }
    const T& operator[](size_t index) const
    {
        if (index >= size) {
            throw out_of_range("<<INDEX OUT OF RANGE>>");
        }
        return data[index];
    }
    bool isEmpty() const 
    {
        return size == 0;
    }
    void pushBack(const T& value)
    {
        if (size == capacity)
        {
            resize();
        }
        data[size++] = value;
    }
    void popBack() 
    {
        if (size == 0) 
        {
            throw underflow_error("<< NO ELEMENTS TO POP >>");
        }
        --size;
    }
    void clear() 
    {
        size = 0;
    }
    void display() const
    {
        if (size == 0)
        {
            cout << "<< VECTOR IS EMPTY >>" << endl;
            return;
        }

        cout << "|| VECTOR CONTAINS || ";
        for (size_t i = 0; i < size; ++i) 
        {
            cout << data[i] << " ";
        }
        cout << endl;
    }
};
