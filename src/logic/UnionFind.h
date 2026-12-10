#ifndef UNIONFIND_H
#define UNIONFIND_H

class UnionFind
{
private:
    int* parent;
    int* rank;
    int count;
    int setCount;

public:
    UnionFind(int size);
    ~UnionFind();
    UnionFind(const UnionFind&) = delete;
    UnionFind& operator=(const UnionFind&) = delete;

    int find(int x);
    bool unite(int a, int b);
    bool sameSet(int a, int b);
    int getParent(int x) const;
    int getSetCount() const;
};

#endif
