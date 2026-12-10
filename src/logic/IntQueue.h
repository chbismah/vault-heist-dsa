#ifndef INTQUEUE_H
#define INTQUEUE_H

class IntQueue
{
private:
    int* data;
    int capacity;
    int front;
    int rear;
    int count;

public:
    IntQueue(int maxItems);
    ~IntQueue();
    IntQueue(const IntQueue&) = delete;
    IntQueue& operator=(const IntQueue&) = delete;

    bool enqueue(int value);
    int dequeue();
    int peek() const;
    bool isEmpty() const;
    int size() const;
    int itemAt(int position) const;
    bool contains(int value) const;
    bool removeValue(int value);
    void clear();
};

#endif
