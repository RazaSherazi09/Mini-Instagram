#pragma once

#include <stdexcept>
#include<iostream>

using namespace std;
template <typename T>
class Queue 
{
private:
    struct Node 
    {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };
    Node* front;
    Node* rear;
public:
    Queue() : front(nullptr), rear(nullptr) {}
    ~Queue() 
    {
        while (!isEmpty()) 
        {
            dequeue();
        }
    }
    bool isEmpty() const 
    {
        return front == nullptr;
    }
    void enqueue(const T& value) 
    {
        Node* newNode = new Node(value);
        if (isEmpty()) 
        {
            front = rear = newNode;
        }
        else 
        {
            rear->next = newNode;
            rear = newNode;
        }
    }
    void dequeue()
    {
        if (isEmpty()) 
        {
            throw runtime_error("QUEUE IS EMPTY");
        }
        Node* temp = front;
        front = front->next;
        delete temp;
        if (front == nullptr)
        {
            rear = nullptr;
        }
    }

    T peekFront() const
    {
        if (isEmpty())
        {
            throw runtime_error("QUEUE IS EMPTY");
        }
        return front->data;
    }
    Queue(const Queue& other) : front(nullptr), rear(nullptr)
    {
        Node* current = other.front;
        while (current != nullptr) 
        {
            enqueue(current->data);
            current = current->next;
        }
    }
    Queue& operator=(const Queue& other) 
    {
        if (this == &other) return *this;
        while (!isEmpty())
        {
            dequeue();
        }
        Node* current = other.front;
        while (current != nullptr)
        {
            enqueue(current->data);
            current = current->next;
        }
        return *this;
    }
};
