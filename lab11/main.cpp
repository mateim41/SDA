#include <iostream>
#include <fstream>
#include "arbore_heap.hpp"

int main()
{
    std::ifstream file("input.txt");
    int n = 50;
    int *vec = new int[n + 1];
    for (int i = 1; i <= n; i++)
        file >> vec[i];
    HeapSort(vec, n);

    for (int i = 1; i <= n; i++)
        std::cout << vec[i] << " ";
    std::cout << "\n";
    delete[] vec;
    return 0;
}