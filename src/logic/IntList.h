#ifndef INTLIST_H
#define INTLIST_H

class IntList
{
private:
    int* data;
    int count;
    int capacity;

    void grow();

public:
    IntList();
    ~IntList();
    IntList(const IntList&) = delete;
    IntList& operator=(const IntList&) = delete;

    void add(int value);
    int get(int index) const;
    void set(int index, int value);
    int size() const;
    bool isEmpty() const;
    bool contains(int value) const;
    int indexOf(int value) const;
    void removeAt(int index);
    void removeLast();
    int last() const;
    void clear();
    void copyFrom(const IntList& other);
};

#endif
