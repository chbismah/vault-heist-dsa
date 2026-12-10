#include "UnionFind.h"

UnionFind::UnionFind(int size)
{
    if (size < 1)
    {
        size = 1;
    }
    count = size;
    setCount = size;
    parent = new int[size];
    rank = new int[size];
    for (int i = 0; i < size; i++)
    {
        parent[i] = i;
        rank[i] = 0;
    }
}

UnionFind::~UnionFind()
{
    delete[] parent;
    delete[] rank;
}

int UnionFind::find(int x)
{
    if (x < 0 || x >= count)
    {
        return -1;
    }
    if (parent[x] != x)
    {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

bool UnionFind::unite(int a, int b)
{
    int rootA = find(a);
    int rootB = find(b);
    if (rootA == -1 || rootB == -1 || rootA == rootB)
    {
        return false;
    }
    if (rank[rootA] < rank[rootB])
    {
        parent[rootA] = rootB;
    }
    else if (rank[rootA] > rank[rootB])
    {
        parent[rootB] = rootA;
    }
    else
    {
        parent[rootB] = rootA;
        rank[rootA]++;
    }
    setCount--;
    return true;
}

bool UnionFind::sameSet(int a, int b)
{
    return find(a) == find(b);
}

int UnionFind::getParent(int x) const
{
    if (x < 0 || x >= count)
    {
        return -1;
    }
    return parent[x];
}

int UnionFind::getSetCount() const
{
    return setCount;
}
