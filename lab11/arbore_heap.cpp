#include <iostream>
#include <algorithm>
#include "arbore_heap.hpp"

// idx - ultima pozitie ocupata din vec

void Insert(int *&vec, int &idx, int x)
{
    vec[++idx] = x;

    int fiu = idx;
    int parinte = fiu / 2;
    while (parinte >= 1)
    {
        if (vec[fiu] > vec[parinte])
        {
            std::swap(vec[fiu], vec[parinte]);
            fiu = parinte;
            parinte /= 2;
        }
        else
            parinte = 0;
    }
}

void Remove(int *&vec, int &idx)
{
    vec[1] = vec[idx--];

    int parinte = 1;
    int fiu = 2 * parinte;
    while (fiu <= idx)
    {
        if (fiu < idx && vec[fiu] < vec[fiu + 1])
            fiu++;
        if (vec[parinte] < vec[fiu])
        {
            std::swap(vec[parinte], vec[fiu]);
            parinte = fiu;
            fiu *= 2;
        }
        else
            fiu = idx + 1;
    }
}

void CreateHeap1(int *&vec, int n)
{
    int idx = 0;
    while (idx < n)
        Insert(vec, idx, vec[idx + 1]);
}

void Retro(int *&vec, int n, int idx)
{
    int parinte = idx;
    int fiu = parinte * 2;

    while (fiu <= n)
    {
        if (fiu < n && vec[fiu] < vec[fiu + 1])
            fiu++;
        if (vec[parinte] < vec[fiu])
        {
            std::swap(vec[parinte], vec[fiu]);
            parinte = fiu;
            fiu *= 2;
        }
        else
            fiu = n + 1;
    }
}
void CreateHeap2(int *&vec, int n)
{
    for (int i = n / 2; i >= 1; i--)
        Retro(vec, n, i);
}

void HeapSort(int *&vec, int n)
{
    CreateHeap1(vec, n);
    // creez heap-ul prima data
    // dupa interschimb elementele si il recreez din nou
    int idx = n;
    while (idx >= 2)
    {
        std::swap(vec[1], vec[idx]);
        idx--;
        CreateHeap1(vec, idx);
    }
}