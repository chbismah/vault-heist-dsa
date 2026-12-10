#ifndef MINHEAP_H
#define MINHEAP_H

class MinHeap
{
private:
    int* keys;
    int* values;
    int* tags;
    int capacity;
    int count;

    bool isSmaller(int a, int b) const;
    void swapItems(int a, int b);
    void siftUp(int index);
    void siftDown(int index);
    void grow();

public:
    MinHeap(int startCapacity);
    ~MinHeap();
    MinHeap(const MinHeap&) = delete;
    MinHeap& operator=(const MinHeap&) = delete;

    void push(int key, int value, int tag);
    bool popMin(int& key, int& value, int& tag);
    bool isEmpty() const;
    int size() const;
    int keyAt(int index) const;
    int valueAt(int index) const;
    int tagAt(int index) const;
    void clear();
};

#endif
