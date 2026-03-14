#pragma once
template <typename T>
class Stack
{
private:
    struct Node
    {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };
    Node* top;
    int size;
public:
    Stack() : top(nullptr), size(0) {}
    ~Stack()
    {
        while (!isEmpty())
        {
            pop();
        }
    }
    Stack(const Stack<T>& other) : top(nullptr), size(0)
    {
        Node* current = other.top;
        while (current)
        {
            push(current->data);
            current = current->next;
        }
    }
    Stack<T>& operator=(const Stack<T>& other)
    {
        if (this != &other)
        {
            while (!isEmpty())
            {
                pop();
            }
            Node* current = other.top;
            while (current)
            {
                push(current->data);
                current = current->next;
            }
        }
        return *this;
    }
    void push(const T& value)
    {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
        size++;
    }
    void pop()
    {
        if (isEmpty())
        {
            cout << "<< STACK UNDERFLOW >>" << endl;
            return;
        }
        Node* temp = top;
        top = top->next;
        delete temp;
        size--;
    }
    T peek() const
    {
        if (isEmpty())
        {
            throw runtime_error("<< STACK IS EMPTY >>");
        }
        return top->data;
    }
    bool isEmpty() const
    {
        return top == nullptr;
    }
    int getSize() const
    {
        return size;
    }
};
