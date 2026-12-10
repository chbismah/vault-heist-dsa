#ifndef INTSTACK_H
#define INTSTACK_H

class IntStack
{
private:
    int* data;
    int capacity;
    int top;

public:
    IntStack(int maxItems);
    ~IntStack();
    IntStack(const IntStack&) = delete;
    IntStack& operator=(const IntStack&) = delete;

    bool push(int value);
    int pop();
    int peek() const;
    bool isEmpty() const;
    int size() const;
    int itemAt(int position) const;
    void clear();
};

#endif
